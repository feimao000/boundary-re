#include "PBKismetDumpCommandlet.h"
#include "Engine/Blueprint.h"
#include "Engine/BlueprintGeneratedClass.h"
#include "UObject/UnrealType.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetRegistry/IAssetRegistry.h"
#include "Engine/DataTable.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBKismet, Log, All);

UPBKismetDumpCommandlet::UPBKismetDumpCommandlet()
{
	IsClient = false;
	IsServer = false;
	IsEditor = true;
	LogToConsole = true;
}

static FString HexOf(const TArray<uint8>& Bytes)
{
	static const TCHAR* HexDigits = TEXT("0123456789abcdef");
	FString Out;
	Out.Reserve(Bytes.Num() * 2);
	for (uint8 B : Bytes)
	{
		Out.AppendChar(HexDigits[(B >> 4) & 0xF]);
		Out.AppendChar(HexDigits[B & 0xF]);
	}
	return Out;
}

int32 UPBKismetDumpCommandlet::Main(const FString& Params)
{
	// 资产根目录参数: -root=/Game/UI
	FString Root = TEXT("/Game");
	FParse::Value(*Params, TEXT("root="), Root);

	// 两种模式: -paths=file.txt 按路径列表加载; 否则按 -root= 目录扫描
	TArray<FAssetData> Assets;
	FString PathListFile;
	if (FParse::Value(*Params, TEXT("paths="), PathListFile))
	{
		TArray<FString> Lines;
		FFileHelper::LoadFileToStringArray(Lines, *PathListFile);
		for (const FString& L : Lines)
		{
			FString P = L.TrimStartAndEnd();
			if (P.IsEmpty() || !P.StartsWith(TEXT("/Game/"))) continue;
			UObject* O = LoadObject<UObject>(nullptr, *P);
			if (!O) { UE_LOG(LogPBKismet, Warning, TEXT("FAILED to load %s"), *P); continue; }
			UE_LOG(LogPBKismet, Display, TEXT("loaded %s (%s)"), *P, *O->GetClass()->GetName());
			Assets.Emplace(FAssetData(O));
		}
		UE_LOG(LogPBKismet, Display, TEXT("loaded from path list: %d assets"), Assets.Num());
	}
	else
	{
		FAssetRegistryModule& ARM = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
		IAssetRegistry& AR = ARM.Get();
		AR.SearchAllAssets(true);
		AR.GetAssetsByPath(FName(*Root), Assets, true, true);
	}

	int32 NFuncs = 0;
	int32 NAssets = 0;
	FString Out;
	Out.Reserve(64 * 1024 * 1024);

	for (const FAssetData& AD : Assets)
	{
		UObject* Obj = AD.GetAsset();
		if (!Obj) continue;
		UClass* Cls = nullptr;
		if (UBlueprint* BP = Cast<UBlueprint>(Obj)) Cls = BP->GeneratedClass;
		else if (UClass* C = Cast<UClass>(Obj)) Cls = C;
		if (!Cls) continue;

		bool bAny = false;
		for (TFieldIterator<UFunction> It(Cls, EFieldIteratorFlags::ExcludeSuper); It; ++It)
		{
			UFunction* Fn = *It;
			if (Fn->Script.Num() == 0) continue;
			FString Sig;
			for (TFieldIterator<FProperty> Pit(Fn); Pit; ++Pit)
			{
				if (!(Pit->PropertyFlags & CPF_Parm)) continue;
				Sig += FString::Printf(TEXT("%s %s|"), *Pit->GetCPPType(), *Pit->GetName());
			}
			Out += FString::Printf(TEXT("%s\t%s\t%d\t%s\t%s\n"),
				*AD.PackageName.ToString(), *Fn->GetName(), Fn->Script.Num(),
				*Fn->GetName(), *HexOf(Fn->Script));
			++NFuncs; bAny = true;
		}
		if (bAny) ++NAssets;
	}

	const FString OutPath = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("kismet_dump.tsv"));
	FFileHelper::SaveStringToFile(Out, *OutPath);
	UE_LOG(LogPBKismet, Display, TEXT("assets=%d funcs=%d -> %s"), NAssets, NFuncs, *OutPath);
	return 0;
}
