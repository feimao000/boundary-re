#include "PBNewWeaponCommandlet.h"
#include "PBTypes.h"
#include "Engine/DataTable.h"
#include "Internationalization/StringTable.h"
#include "Internationalization/StringTableCore.h"
#include "Misc/PackageName.h"
#include "UObject/SavePackage.h"
#include "UObject/Package.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBNewWeapon, Log, All);

static const TCHAR* DT_PATH = TEXT("/Game/GameData/CSVConfig/Item/Release/DT_WeaponDefinition_Release");
static const TCHAR* ST_PATH = TEXT("/Game/StringTable/Localization/Item/Weapon/Weapon");
static const TCHAR* CHAR_PATH = TEXT("/Game/GameData/CSVConfig/Item/Release/DT_CharacterDefinition_EarlyAccess");
static const TCHAR* REDIR_PATH = TEXT("/Game/GameData/CSVConfig/ItemIDRedirection/DT_WeaponDefinitionRedirection");
static const TCHAR* RAW_PATH = TEXT("/Game/GameData/CSVConfig/Item/DT_RawItemType");
static const TCHAR* ITEMTYPE_PATH = TEXT("/Game/GameData/CSVConfig/Item/DT_ItemType");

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
	// Proper "new weapon" pipeline with the DT_ItemType role-prefixed rows added too.
	const FName SrcRow(TEXT("GSW-AR"));
	const FName NewRow(TEXT("NOVA-01"));
	const TCHAR* NewNameKey = TEXT("ITEM_WEAPON_NOVA-01.NAME");
	const TCHAR* NewDescKey = TEXT("ITEM_WEAPON_NOVA-01.DESCRIPTION");
	const TCHAR* NewDisplayName = TEXT("NOVA-01");
	const TCHAR* NewDescription = TEXT("A brand new weapon forged from GSW-AR.");
	static const TCHAR* Roles[] = { TEXT("PEACE"), TEXT("PROBE"), TEXT("SNIPER"), TEXT("FORT"), TEXT("SPIKE"), TEXT("FIXER") };

	UE_LOG(LogPBNewWeapon, Display, TEXT("=== PBNewWeapon start (new row + role-prefixed ItemType) ==="));

	// 1) String table
	UStringTable* ST = LoadObject<UStringTable>(nullptr, ST_PATH);
	if (!ST) { UE_LOG(LogPBNewWeapon, Error, TEXT("failed to load string table %s"), ST_PATH); return 1; }
	{
		FStringTableRef TableRef = ST->GetMutableStringTable();
		TableRef->SetSourceString(NewNameKey, NewDisplayName);
		TableRef->SetSourceString(NewDescKey, NewDescription);
		UE_LOG(LogPBNewWeapon, Display, TEXT("string table entries set"));
	}

	// 2) Weapon definition row (Release)
	UDataTable* DT = LoadObject<UDataTable>(nullptr, DT_PATH);
	if (!DT) { UE_LOG(LogPBNewWeapon, Error, TEXT("failed to load %s"), DT_PATH); return 1; }
	FPBWeaponDefinitionRow* Src = DT->FindRow<FPBWeaponDefinitionRow>(SrcRow, TEXT("src"), false);
	if (!Src) { UE_LOG(LogPBNewWeapon, Error, TEXT("source row %s not found"), *SrcRow.ToString()); return 1; }
	{
		FPBWeaponDefinitionRow New = *Src;
		New.Description.DisplayName = FText::FromStringTable(ST_PATH, NewNameKey);
		New.Description.Description = FText::FromStringTable(ST_PATH, NewDescKey);
		New.Quota = 9;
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

	// 3) Redirection rows: <ROLE>_NOVA-01 -> NOVA-01
	UDataTable* Redir = LoadObject<UDataTable>(nullptr, REDIR_PATH);
	if (!Redir) { UE_LOG(LogPBNewWeapon, Error, TEXT("failed to load %s"), REDIR_PATH); return 1; }
	{
		int32 Added = 0, Updated = 0;
		for (const TCHAR* Role : Roles)
		{
			FName RowName(*FString::Printf(TEXT("%s_%s"), Role, *NewRow.ToString()));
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
		// bare NOVA-01
		if (FPBItemTypeRow* Ex = ItemTypeDT->FindRow<FPBItemTypeRow>(NewRow, TEXT("itc"), false))
		{
			*Ex = *SrcIT;
		}
		else
		{
			ItemTypeDT->AddRow(NewRow, *SrcIT);
		}
		// role-prefixed rows
		int32 Added = 0, MissingSrc = 0;
		for (const TCHAR* Role : Roles)
		{
			FName RoleSrc(*FString::Printf(TEXT("%s_%s"), Role, *SrcRow.ToString()));
			FName RoleNew(*FString::Printf(TEXT("%s_%s"), Role, *NewRow.ToString()));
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
			// 该 Raw 武器的角色变体列表：必须是本武器的 <ROLE>_<ID>，否则客户端反查/解锁判定失败
			NRaw->RedirectionItemArray.Reset();
			for (const TCHAR* Role : Roles)
			{
				NRaw->RedirectionItemArray.Add(FName(*FString::Printf(TEXT("%s_%s"), Role, *NewRow.ToString())));
			}
			UE_LOG(LogPBNewWeapon, Display, TEXT("RawItemType: rows=%d, RedirectionItemArray=%d"), RawDT->GetRowMap().Num(), NRaw->RedirectionItemArray.Num());
		}
		else
		{
			UE_LOG(LogPBNewWeapon, Error, TEXT("RawItemType: failed to get %s row after add"), *NewRow.ToString());
			return 1;
		}
	}

	// 6) Character definition: add <ROLE>_NOVA-01 to WeaponScope
	UDataTable* CharDT = LoadObject<UDataTable>(nullptr, CHAR_PATH);
	if (!CharDT) { UE_LOG(LogPBNewWeapon, Error, TEXT("failed to load %s"), CHAR_PATH); return 1; }
	{
		int32 Mod = 0;
		static const TCHAR* HiddenWeapons[] = { TEXT("RU-KP9"), TEXT("RU-PTRD"), TEXT("RU-TP82") };
		for (const TCHAR* Role : Roles)
		{
			FPBCharacterDefinitionRow* Row = CharDT->FindRow<FPBCharacterDefinitionRow>(FName(Role), TEXT("charc"), false);
			if (!Row) { UE_LOG(LogPBNewWeapon, Warning, TEXT("character row %s not found"), Role); continue; }
			const int32 Before = Row->CustomScope.WeaponScope.Num();
			Row->CustomScope.WeaponScope.AddUnique(FName(*FString::Printf(TEXT("%s_%s"), Role, *NewRow.ToString())));
			for (const TCHAR* HW : HiddenWeapons)
			{
				Row->CustomScope.WeaponScope.AddUnique(FName(*FString::Printf(TEXT("%s_%s"), Role, HW)));
			}
			UE_LOG(LogPBNewWeapon, Display, TEXT("  %s WeaponScope %d -> %d"), Role, Before, Row->CustomScope.WeaponScope.Num());
			++Mod;
		}
		UE_LOG(LogPBNewWeapon, Display, TEXT("character rows modified = %d"), Mod);
	}

	// 7) Weapon progression rows (成长线): copy GSW-AR_* rows to NOVA-01_*
	static const TCHAR* PROGW_PATH = TEXT("/Game/GameData/CSVConfig/Quest/Release/DT_Progression_Weapon");
	UDataTable* ProgW = LoadObject<UDataTable>(nullptr, PROGW_PATH);
	bool bG = false;
	if (ProgW)
	{
		TArray<FName> RowNames = ProgW->GetRowNames();
		int32 Added = 0;
		for (const FName& RN : RowNames)
		{
			FString S = RN.ToString();
			if (!S.StartsWith(TEXT("GSW-AR_"))) continue;
			FString Suffix = S.Mid(7); // after "GSW-AR_"
			FName NewName(*FString::Printf(TEXT("NOVA-01_%s"), *Suffix));
			if (ProgW->FindRow<FPBProgressionRow>(NewName, TEXT("pwc"), false)) continue;
			FPBProgressionRow* SrcPRow = ProgW->FindRow<FPBProgressionRow>(RN, TEXT("pws"), false);
			if (!SrcPRow) continue;
			FPBProgressionRow New = *SrcPRow;
			New.QuestID = FName(*FString::Printf(TEXT("NOVA-%s"), *Suffix));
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

	// 8) 解锁条件实验 (DT_ProgressionItem):
	//    - PEACE_GSW-AR 的 ProgressionID 改成难以达成 (PEACE_Level99) -> 看 GSW-AR 是否变锁
	//    - 新增 PEACE_NOVA-01 行 (ProgressionID=PEACE_Level13) -> 看 NOVA-01 是否解锁
	static const TCHAR* PROGI_PATH = TEXT("/Game/GameData/CSVConfig/Quest/DT_ProgressionItem");
	UDataTable* ProgI = LoadObject<UDataTable>(nullptr, PROGI_PATH);
	bool bH = false;
	if (ProgI)
	{
		FPBProgressionItemRow* G = ProgI->FindRow<FPBProgressionItemRow>(FName(TEXT("PEACE_GSW-AR")), TEXT("pi1"), false);
		if (G)
		{
			FPBProgressionItemRow NovaRow = *G;
			FName NovaKey(TEXT("PEACE_NOVA-01"));
			if (!ProgI->FindRow<FPBProgressionItemRow>(NovaKey, TEXT("pi2"), false))
			{
				ProgI->AddRow(NovaKey, NovaRow);
				UE_LOG(LogPBNewWeapon, Display, TEXT("ProgressionItem: added %s (ProgressionID=%s)"), *NovaKey.ToString(), *NovaRow.ProgressionID.ToString());
			}
			FName OldId = G->ProgressionID;
			G->ProgressionID = FName(TEXT("PEACE_Level99"));
			UE_LOG(LogPBNewWeapon, Display, TEXT("ProgressionItem: PEACE_GSW-AR ProgressionID %s -> PEACE_Level99"), *OldId.ToString());
		}
		else
		{
			UE_LOG(LogPBNewWeapon, Warning, TEXT("ProgressionItem: PEACE_GSW-AR row missing"));
		}
		bH = SaveAsset(ProgI);
	}
	else
	{
		UE_LOG(LogPBNewWeapon, Warning, TEXT("failed to load %s"), PROGI_PATH);
	}

	// 9) DT_WeaponPartSlotPaintingScope: 每把武器都有一行 (裸武器 id 作行名)。补 NOVA-01 行。
	static const TCHAR* PAINT_PATH = TEXT("/Game/GameData/CSVConfig/ItemIDRedirection/DT_WeaponPartSlotPaintingScope");
	UDataTable* PaintDT = LoadObject<UDataTable>(nullptr, PAINT_PATH);
	bool bI = false;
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
