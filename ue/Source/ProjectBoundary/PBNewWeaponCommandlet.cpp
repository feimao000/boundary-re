#include "PBNewWeaponCommandlet.h"
#include "PBTypes.h"
#include "Engine/DataTable.h"
#include "Internationalization/StringTable.h"
#include "Internationalization/StringTableCore.h"
#include "Misc/PackageName.h"
#include "Misc/FileHelper.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "UObject/SavePackage.h"
#include "UObject/Package.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBNewWeapon, Log, All);

static const TCHAR* ST_PATH = TEXT("/Game/StringTable/Localization/Item/Weapon/Weapon");
static const TCHAR* DT_PATH = TEXT("/Game/GameData/CSVConfig/Item/Release/DT_WeaponDefinition_Release");
static const TCHAR* CHAR_PATH = TEXT("/Game/GameData/CSVConfig/Item/Release/DT_CharacterDefinition_EarlyAccess");
static const TCHAR* REDIR_PATH = TEXT("/Game/GameData/CSVConfig/ItemIDRedirection/DT_WeaponDefinitionRedirection");
static const TCHAR* RAW_PATH = TEXT("/Game/GameData/CSVConfig/Item/DT_RawItemType");
static const TCHAR* ITEMTYPE_PATH = TEXT("/Game/GameData/CSVConfig/Item/DT_ItemType");
static const TCHAR* PROGW_PATH = TEXT("/Game/GameData/CSVConfig/Quest/Release/DT_Progression_Weapon");
static const TCHAR* PROGI_PATH = TEXT("/Game/GameData/CSVConfig/Quest/DT_ProgressionItem");
static const TCHAR* PAINT_PATH = TEXT("/Game/GameData/CSVConfig/ItemIDRedirection/DT_WeaponPartSlotPaintingScope");

// 新增武器规格（来自 -Spec=<json>；缺省等价于 NOVA-01）
struct FNewWeaponSpec
{
	FString Id = TEXT("NOVA-01");
	FString Source = TEXT("GSW-AR");
	FString DisplayName = TEXT("NOVA-01");
	FString Description = TEXT("A brand new weapon.");
	int32 Quota = 9;
	TArray<FString> Roles;
	bool bAddHiddenWeapons = false;
	bool bAddProgressionWeapon = true;
	bool bAddProgressionItem = false;
	bool bAddPartSlotPaintingScope = true;

	FNewWeaponSpec()
	{
		Roles = { TEXT("PEACE"), TEXT("PROBE"), TEXT("SNIPER"), TEXT("FORT"), TEXT("SPIKE"), TEXT("FIXER") };
	}
};

static FString JsonGetStr(const TSharedPtr<FJsonObject>& O, const TCHAR* Key, const FString& Def)
{
	FString V;
	if (O.IsValid() && O->TryGetStringField(Key, V)) return V;
	return Def;
}

static int32 JsonGetInt(const TSharedPtr<FJsonObject>& O, const TCHAR* Key, int32 Def)
{
	double V = 0.0;
	if (O.IsValid() && O->TryGetNumberField(Key, V)) return (int32)V;
	return Def;
}

static bool JsonGetBool(const TSharedPtr<FJsonObject>& O, const TCHAR* Key, bool Def)
{
	bool V = false;
	if (O.IsValid() && O->TryGetBoolField(Key, V)) return V;
	return Def;
}

static void LoadSpec(const FString& SpecFile, FNewWeaponSpec& S)
{
	FString Text;
	if (SpecFile.IsEmpty() || !FFileHelper::LoadFileToString(Text, *SpecFile))
	{
		UE_LOG(LogPBNewWeapon, Display, TEXT("no spec file (%s), using defaults"), *SpecFile);
		return;
	}
	TSharedPtr<FJsonObject> Obj;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Text);
	if (!FJsonSerializer::Deserialize(Reader, Obj) || !Obj.IsValid())
	{
		UE_LOG(LogPBNewWeapon, Error, TEXT("failed to parse spec json: %s"), *SpecFile);
		return;
	}
	S.Id = JsonGetStr(Obj, TEXT("id"), S.Id);
	S.Source = JsonGetStr(Obj, TEXT("source"), S.Source);
	S.DisplayName = JsonGetStr(Obj, TEXT("display_name"), S.DisplayName);
	S.Description = JsonGetStr(Obj, TEXT("description"), S.Description);
	S.Quota = JsonGetInt(Obj, TEXT("quota"), S.Quota);
	S.bAddHiddenWeapons = JsonGetBool(Obj, TEXT("add_hidden_weapons"), S.bAddHiddenWeapons);
	S.bAddProgressionWeapon = JsonGetBool(Obj, TEXT("add_progression_weapon"), S.bAddProgressionWeapon);
	S.bAddProgressionItem = JsonGetBool(Obj, TEXT("add_progression_item"), S.bAddProgressionItem);
	S.bAddPartSlotPaintingScope = JsonGetBool(Obj, TEXT("add_part_slot_painting_scope"), S.bAddPartSlotPaintingScope);
	const TArray<TSharedPtr<FJsonValue>>* Arr = nullptr;
	if (Obj->TryGetArrayField(TEXT("roles"), Arr) && Arr)
	{
		S.Roles.Reset();
		for (const TSharedPtr<FJsonValue>& V : *Arr)
		{
			FString Role;
			if (V.IsValid() && V->TryGetString(Role) && !Role.IsEmpty())
			{
				S.Roles.Add(Role);
			}
		}
	}
}

UPBNewWeaponCommandlet::UPBNewWeaponCommandlet()
{
	IsClient = false;
	IsServer = false;
	IsEditor = true;
	LogToConsole = true;
}

static bool SaveAsset(UObject* Asset)
{
	if (!Asset) return false;
	UPackage* Pkg = Asset->GetOutermost();
	Pkg->MarkPackageDirty();

	FString FileName;
	if (!FPackageName::TryConvertLongPackageNameToFilename(Pkg->GetName(), FileName, FPackageName::GetAssetPackageExtension()))
	{
		UE_LOG(LogPBNewWeapon, Error, TEXT("cannot resolve filename for %s"), *Pkg->GetName());
		return false;
	}

	const bool bOk = UPackage::SavePackage(
		Pkg, nullptr,
		RF_Public | RF_Standalone,
		*FileName,
		GError, nullptr,
		false, true, SAVE_NoError);
	UE_LOG(LogPBNewWeapon, Display, TEXT("save %s -> %s : %s"), *Pkg->GetName(), *FileName, bOk ? TEXT("OK") : TEXT("FAIL"));
	return bOk;
}

int32 UPBNewWeaponCommandlet::Main(const FString& Params)
{
	FNewWeaponSpec Spec;
	FString SpecFile;
	if (FParse::Value(*Params, TEXT("Spec="), SpecFile))
	{
		LoadSpec(SpecFile, Spec);
	}

	const FName SrcRow(*Spec.Source);
	const FName NewRow(*Spec.Id);
	const FString IdStr = Spec.Id;
	const FString NameKey = FString::Printf(TEXT("ITEM_WEAPON_%s.NAME"), *IdStr);
	const FString DescKey = FString::Printf(TEXT("ITEM_WEAPON_%s.DESCRIPTION"), *IdStr);

	UE_LOG(LogPBNewWeapon, Display, TEXT("=== PBNewWeapon start: %s (from %s), roles=%d ==="),
		*IdStr, *Spec.Source, Spec.Roles.Num());

	// 1) String table
	UStringTable* ST = LoadObject<UStringTable>(nullptr, ST_PATH);
	if (!ST) { UE_LOG(LogPBNewWeapon, Error, TEXT("failed to load string table %s"), ST_PATH); return 1; }
	{
		FStringTableRef TableRef = ST->GetMutableStringTable();
		TableRef->SetSourceString(NameKey, Spec.DisplayName);
		TableRef->SetSourceString(DescKey, Spec.Description);
		UE_LOG(LogPBNewWeapon, Display, TEXT("string table entries set (%s)"), *NameKey);
	}

	// 2) Weapon definition row (Release)
	UDataTable* DT = LoadObject<UDataTable>(nullptr, DT_PATH);
	if (!DT) { UE_LOG(LogPBNewWeapon, Error, TEXT("failed to load %s"), DT_PATH); return 1; }
	FPBWeaponDefinitionRow* Src = DT->FindRow<FPBWeaponDefinitionRow>(SrcRow, TEXT("src"), false);
	if (!Src) { UE_LOG(LogPBNewWeapon, Error, TEXT("source row %s not found"), *SrcRow.ToString()); return 1; }
	{
		FPBWeaponDefinitionRow New = *Src;
		New.Description.DisplayName = FText::FromStringTable(ST_PATH, NameKey);
		New.Description.Description = FText::FromStringTable(ST_PATH, DescKey);
		New.Quota = Spec.Quota;
		if (FPBWeaponDefinitionRow* Exist = DT->FindRow<FPBWeaponDefinitionRow>(NewRow, TEXT("chk"), false))
		{
			*Exist = New;
			UE_LOG(LogPBNewWeapon, Display, TEXT("WeaponDefinition: row %s updated in place, rows=%d"), *NewRow.ToString(), DT->GetRowMap().Num());
		}
		else
		{
			DT->AddRow(NewRow, New);
			UE_LOG(LogPBNewWeapon, Display, TEXT("WeaponDefinition: row %s added, rows=%d"), *NewRow.ToString(), DT->GetRowMap().Num());
		}
	}

	// 3) Redirection rows: <ROLE>_<ID> -> <ID>
	UDataTable* Redir = LoadObject<UDataTable>(nullptr, REDIR_PATH);
	if (!Redir) { UE_LOG(LogPBNewWeapon, Error, TEXT("failed to load %s"), REDIR_PATH); return 1; }
	{
		int32 Added = 0, Updated = 0;
		for (const FString& Role : Spec.Roles)
		{
			FName RowName(*FString::Printf(TEXT("%s_%s"), *Role, *IdStr));
			if (FPBWeaponDefinitionRedirectionRow* Ex = Redir->FindRow<FPBWeaponDefinitionRedirectionRow>(RowName, TEXT("rc"), false))
			{
				Ex->WeaponDefinitionID = NewRow; ++Updated;
			}
			else
			{
				FPBWeaponDefinitionRedirectionRow R;
				R.WeaponDefinitionID = NewRow;
				Redir->AddRow(RowName, R);
				++Added;
			}
		}
		UE_LOG(LogPBNewWeapon, Display, TEXT("Redirection: added=%d updated=%d rows=%d"), Added, Updated, Redir->GetRowMap().Num());
	}

	// 4) ItemType rows (bare + role-prefixed)
	UDataTable* ItemTypeDT = LoadObject<UDataTable>(nullptr, ITEMTYPE_PATH);
	if (!ItemTypeDT) { UE_LOG(LogPBNewWeapon, Error, TEXT("failed to load %s"), ITEMTYPE_PATH); return 1; }
	{
		FPBItemTypeRow* SrcIT = ItemTypeDT->FindRow<FPBItemTypeRow>(SrcRow, TEXT("it"), false);
		if (!SrcIT) { UE_LOG(LogPBNewWeapon, Error, TEXT("ItemType source %s missing"), *SrcRow.ToString()); return 1; }
		if (FPBItemTypeRow* Ex = ItemTypeDT->FindRow<FPBItemTypeRow>(NewRow, TEXT("itc"), false))
		{
			*Ex = *SrcIT;
		}
		else
		{
			ItemTypeDT->AddRow(NewRow, *SrcIT);
		}
		int32 Added = 0, MissingSrc = 0;
		for (const FString& Role : Spec.Roles)
		{
			FName RoleSrc(*FString::Printf(TEXT("%s_%s"), *Role, *Spec.Source));
			FName RoleNew(*FString::Printf(TEXT("%s_%s"), *Role, *IdStr));
			FPBItemTypeRow* RSrc = ItemTypeDT->FindRow<FPBItemTypeRow>(RoleSrc, TEXT("itr"), false);
			if (!RSrc) { ++MissingSrc; UE_LOG(LogPBNewWeapon, Warning, TEXT("ItemType: role source %s missing, fall back to %s"), *RoleSrc.ToString(), *SrcRow.ToString()); RSrc = SrcIT; }
			if (FPBItemTypeRow* Ex = ItemTypeDT->FindRow<FPBItemTypeRow>(RoleNew, TEXT("itr2"), false))
			{
				*Ex = *RSrc;
			}
			else
			{
				ItemTypeDT->AddRow(RoleNew, *RSrc);
				++Added;
			}
		}
		UE_LOG(LogPBNewWeapon, Display, TEXT("ItemType: role rows added=%d missingSrc=%d rows=%d"), Added, MissingSrc, ItemTypeDT->GetRowMap().Num());
	}

	// 5) RawItemType row (bare)
	UDataTable* RawDT = LoadObject<UDataTable>(nullptr, RAW_PATH);
	if (!RawDT) { UE_LOG(LogPBNewWeapon, Error, TEXT("failed to load %s"), RAW_PATH); return 1; }
	{
		FPBRawItemTypeRow* SrcRaw = RawDT->FindRow<FPBRawItemTypeRow>(SrcRow, TEXT("raw"), false);
		if (!SrcRaw) { UE_LOG(LogPBNewWeapon, Error, TEXT("RawItemType source %s missing"), *SrcRow.ToString()); return 1; }
		FPBRawItemTypeRow* NRaw = nullptr;
		if (FPBRawItemTypeRow* Ex = RawDT->FindRow<FPBRawItemTypeRow>(NewRow, TEXT("rawc"), false))
		{
			*Ex = *SrcRaw;
			NRaw = Ex;
		}
		else
		{
			RawDT->AddRow(NewRow, *SrcRaw);
			NRaw = RawDT->FindRow<FPBRawItemTypeRow>(NewRow, TEXT("rawn"), false);
		}
		if (NRaw)
		{
			NRaw->RedirectionItemArray.Reset();
			for (const FString& Role : Spec.Roles)
			{
				NRaw->RedirectionItemArray.Add(FName(*FString::Printf(TEXT("%s_%s"), *Role, *IdStr)));
			}
			UE_LOG(LogPBNewWeapon, Display, TEXT("RawItemType: rows=%d, RedirectionItemArray=%d"), RawDT->GetRowMap().Num(), NRaw->RedirectionItemArray.Num());
		}
		else
		{
			UE_LOG(LogPBNewWeapon, Error, TEXT("RawItemType: failed to get %s row after add"), *NewRow.ToString());
			return 1;
		}
	}

	// 6) Character definition: add <ROLE>_<ID> to WeaponScope
	UDataTable* CharDT = LoadObject<UDataTable>(nullptr, CHAR_PATH);
	if (!CharDT) { UE_LOG(LogPBNewWeapon, Error, TEXT("failed to load %s"), CHAR_PATH); return 1; }
	{
		int32 Mod = 0;
		static const TCHAR* HiddenWeapons[] = { TEXT("RU-KP9"), TEXT("RU-PTRD"), TEXT("RU-TP82") };
		for (const FString& Role : Spec.Roles)
		{
			FPBCharacterDefinitionRow* Row = CharDT->FindRow<FPBCharacterDefinitionRow>(FName(*Role), TEXT("charc"), false);
			if (!Row) { UE_LOG(LogPBNewWeapon, Warning, TEXT("character row %s not found"), *Role); continue; }
			const int32 Before = Row->CustomScope.WeaponScope.Num();
			Row->CustomScope.WeaponScope.AddUnique(FName(*FString::Printf(TEXT("%s_%s"), *Role, *IdStr)));
			if (Spec.bAddHiddenWeapons)
			{
				for (const TCHAR* HW : HiddenWeapons)
				{
					Row->CustomScope.WeaponScope.AddUnique(FName(*FString::Printf(TEXT("%s_%s"), *Role, HW)));
				}
			}
			UE_LOG(LogPBNewWeapon, Display, TEXT("  %s WeaponScope %d -> %d"), *Role, Before, Row->CustomScope.WeaponScope.Num());
			++Mod;
		}
		UE_LOG(LogPBNewWeapon, Display, TEXT("character rows modified = %d"), Mod);
	}

	// 7) Weapon progression rows (成长线): copy <Source>_* rows to <Id>_*
	bool bG = true;
	if (Spec.bAddProgressionWeapon)
	{
		UDataTable* ProgW = LoadObject<UDataTable>(nullptr, PROGW_PATH);
		bG = false;
		if (ProgW)
		{
			TArray<FName> RowNames = ProgW->GetRowNames();
			int32 Added = 0;
			for (const FName& RN : RowNames)
			{
				FString S = RN.ToString();
				FString Prefix = Spec.Source + TEXT("_");
				if (!S.StartsWith(Prefix)) continue;
				FString Suffix = S.Mid(Prefix.Len());
				FName NewName(*FString::Printf(TEXT("%s_%s"), *IdStr, *Suffix));
				if (ProgW->FindRow<FPBProgressionRow>(NewName, TEXT("pwc"), false)) continue;
				FPBProgressionRow* SrcPRow = ProgW->FindRow<FPBProgressionRow>(RN, TEXT("pws"), false);
				if (!SrcPRow) continue;
				FPBProgressionRow New = *SrcPRow;
				New.QuestID = FName(*FString::Printf(TEXT("%s-%s"), *IdStr, *Suffix));
				ProgW->AddRow(NewName, New);
				++Added;
			}
			UE_LOG(LogPBNewWeapon, Display, TEXT("Progression_Weapon: added=%d rows=%d"), Added, ProgW->GetRowMap().Num());
			bG = SaveAsset(ProgW);
		}
		else
		{
			UE_LOG(LogPBNewWeapon, Warning, TEXT("failed to load %s"), PROGW_PATH);
		}
	}

	// 8) 解锁条件实验 (默认不做；仅 spec 显式打开时)
	bool bH = true;
	if (Spec.bAddProgressionItem)
	{
		UDataTable* ProgI = LoadObject<UDataTable>(nullptr, PROGI_PATH);
		bH = false;
		if (ProgI)
		{
			FString SrcKey = TEXT("PEACE_") + Spec.Source;
			FPBProgressionItemRow* G = ProgI->FindRow<FPBProgressionItemRow>(FName(*SrcKey), TEXT("pi1"), false);
			if (G)
			{
				FString NewKey = TEXT("PEACE_") + IdStr;
				FPBProgressionItemRow NovaRow = *G;
				if (!ProgI->FindRow<FPBProgressionItemRow>(FName(*NewKey), TEXT("pi2"), false))
				{
					ProgI->AddRow(FName(*NewKey), NovaRow);
					UE_LOG(LogPBNewWeapon, Display, TEXT("ProgressionItem: added %s (ProgressionID=%s)"), *NewKey, *NovaRow.ProgressionID.ToString());
				}
				FName OldId = G->ProgressionID;
				G->ProgressionID = FName(TEXT("PEACE_Level99"));
				UE_LOG(LogPBNewWeapon, Display, TEXT("ProgressionItem: %s ProgressionID %s -> PEACE_Level99"), *SrcKey, *OldId.ToString());
			}
			else
			{
				UE_LOG(LogPBNewWeapon, Warning, TEXT("ProgressionItem: %s row missing"), *SrcKey);
			}
			bH = SaveAsset(ProgI);
		}
		else
		{
			UE_LOG(LogPBNewWeapon, Warning, TEXT("failed to load %s"), PROGI_PATH);
		}
	}

	// 9) DT_WeaponPartSlotPaintingScope
	bool bI = true;
	if (Spec.bAddPartSlotPaintingScope)
	{
		UDataTable* PaintDT = LoadObject<UDataTable>(nullptr, PAINT_PATH);
		bI = false;
		if (PaintDT)
		{
			FPBWeaponPartSlotPaintingScopeRow* SrcPaint = PaintDT->FindRow<FPBWeaponPartSlotPaintingScopeRow>(SrcRow, TEXT("pt1"), false);
			if (SrcPaint)
			{
				if (!PaintDT->FindRow<FPBWeaponPartSlotPaintingScopeRow>(NewRow, TEXT("pt2"), false))
				{
					FPBWeaponPartSlotPaintingScopeRow NewPaint = *SrcPaint;
					PaintDT->AddRow(NewRow, NewPaint);
					UE_LOG(LogPBNewWeapon, Display, TEXT("WeaponPartSlotPaintingScope: added %s, rows=%d"), *NewRow.ToString(), PaintDT->GetRowMap().Num());
				}
				else
				{
					UE_LOG(LogPBNewWeapon, Display, TEXT("WeaponPartSlotPaintingScope: %s already exists"), *NewRow.ToString());
				}
			}
			else
			{
				UE_LOG(LogPBNewWeapon, Warning, TEXT("WeaponPartSlotPaintingScope: source %s missing"), *SrcRow.ToString());
			}
			bI = SaveAsset(PaintDT);
		}
		else
		{
			UE_LOG(LogPBNewWeapon, Warning, TEXT("failed to load %s"), PAINT_PATH);
		}
	}

	const bool bA = SaveAsset(ST);
	const bool bB = SaveAsset(DT);
	const bool bC = SaveAsset(Redir);
	const bool bD = SaveAsset(ItemTypeDT);
	const bool bE = SaveAsset(RawDT);
	const bool bF = SaveAsset(CharDT);
	UE_LOG(LogPBNewWeapon, Display, TEXT("=== done ST=%d DT=%d REDIR=%d ITEMTYPE=%d RAW=%d CHAR=%d PROGW=%d PROGI=%d PAINT=%d ==="),
		bA ? 1 : 0, bB ? 1 : 0, bC ? 1 : 0, bD ? 1 : 0, bE ? 1 : 0, bF ? 1 : 0, bG ? 1 : 0, bH ? 1 : 0, bI ? 1 : 0);
	return (bA && bB && bC && bD && bE && bF && bG && bH && bI) ? 0 : 1;
}
