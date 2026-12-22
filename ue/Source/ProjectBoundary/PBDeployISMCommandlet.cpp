// PBDeployISMCommandlet.cpp -- native BP ISM deployment (see header).
// Per job: fresh level saved at the rebuilt asset path; every static_mesh item deploys
// as an instance of its resolved mesh (BP templates via the mesh table; unresolvable
// meshes fall back to the engine cube placeholder). Lights: counted, spawn pending.
#include "PBDeployISMCommandlet.h"

#include "Engine/World.h"
#include "Engine/Level.h"
#include "Engine/StaticMeshActor.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/PackageName.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "UObject/Package.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonWriter.h"
#include "Dom/JsonObject.h"

UPBDeployISMCommandlet::UPBDeployISMCommandlet(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	LogToConsole = true;
}

#if WITH_EDITOR
static UStaticMesh* LoadMeshOrCube(const FString& MeshPath, bool& bPlaceholder)
{
	if (UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, *MeshPath))
	{
		bPlaceholder = false;
		return Mesh;
	}
	bPlaceholder = true;
	return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
}

static FVector VecFromJson(const TArray<TSharedPtr<FJsonValue>>& Arr)
{
	return Arr.Num() >= 3 ? FVector(Arr[0]->AsNumber(), Arr[1]->AsNumber(), Arr[2]->AsNumber())
	                      : FVector::ZeroVector;
}
#endif

int32 UPBDeployISMCommandlet::Main(const FString& Params)
{
#if !WITH_EDITOR
	UE_LOG(LogTemp, Error, TEXT("PBDeployISM requires the editor target"));
	return 2;
#else
	FString ConfigPath, OutDir, BPTable;
	FParse::Value(*Params, TEXT("Config="), ConfigPath);
	FParse::Value(*Params, TEXT("OutDir="), OutDir);
	FParse::Value(*Params, TEXT("BPTable="), BPTable);
	if (OutDir.IsEmpty())
	{
		OutDir = FPaths::ProjectSavedDir() / TEXT("PBDeployISM");
	}
	if (ConfigPath.IsEmpty() || BPTable.IsEmpty())
	{
		UE_LOG(LogTemp, Error, TEXT("PBDeployISM: -Config= and -BPTable= are required"));
		return 2;
	}

	FString CfgRaw;
	if (!FFileHelper::LoadFileToString(CfgRaw, *ConfigPath))
	{
		UE_LOG(LogTemp, Error, TEXT("PBDeployISM: cannot read config %s"), *ConfigPath);
		return 2;
	}
	TSharedPtr<FJsonObject> CfgRoot;
	{
		TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(CfgRaw);
		if (!FJsonSerializer::Deserialize(Reader, CfgRoot) || !CfgRoot.IsValid())
		{
			UE_LOG(LogTemp, Error, TEXT("PBDeployISM: bad config json"));
			return 2;
		}
	}
	const TArray<TSharedPtr<FJsonValue>>* Jobs = nullptr;
	if (!CfgRoot->TryGetArrayField(TEXT("jobs"), Jobs) || !Jobs || Jobs->Num() == 0)
	{
		UE_LOG(LogTemp, Error, TEXT("PBDeployISM: expected a non-empty jobs array"));
		return 2;
	}

	FString BPTableRaw;
	if (!FFileHelper::LoadFileToString(BPTableRaw, *BPTable))
	{
		UE_LOG(LogTemp, Error, TEXT("PBDeployISM: cannot read bp table %s"), *BPTable);
		return 2;
	}
	TSharedPtr<FJsonObject> BPT;
	{
		TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(BPTableRaw);
		if (!FJsonSerializer::Deserialize(Reader, BPT) || !BPT.IsValid())
		{
			UE_LOG(LogTemp, Error, TEXT("PBDeployISM: bad bp table json %s"), *BPTable);
			return 2;
		}
	}

	if (!IFileManager::Get().DirectoryExists(*OutDir) && !IFileManager::Get().MakeDirectory(*OutDir, true))
	{
		UE_LOG(LogTemp, Error, TEXT("PBDeployISM: cannot create report directory %s"), *OutDir);
		return 2;
	}
	int32 TotalOk = 0;
	for (const TSharedPtr<FJsonValue>& JV : *Jobs)
	{
		TSharedPtr<FJsonObject> Job;
		if (JV.IsValid()) Job = JV->AsObject();
		FString MapName, AssetPath, ExportPath, MapFilename;
		if (!Job.IsValid() || !Job->TryGetStringField(TEXT("map"), MapName) || MapName.IsEmpty()
			|| !Job->TryGetStringField(TEXT("asset"), AssetPath)
			|| !Job->TryGetStringField(TEXT("json"), ExportPath) || ExportPath.IsEmpty()
			|| !FPackageName::IsValidLongPackageName(AssetPath)
			|| !FPackageName::TryConvertLongPackageNameToFilename(AssetPath, MapFilename, FPackageName::GetMapPackageExtension()))
		{
			UE_LOG(LogTemp, Error, TEXT("PBDeployISM: invalid map, asset or json field (%s)"), *MapName);
			continue;
		}

		// 复用批次目录时，读取输入失败也不能留下上次的成功状态。
		const FString ResPath = OutDir / (FPaths::MakeValidFileName(MapName.Replace(TEXT("/"), TEXT("__"))) + TEXT(".json"));
		TSharedRef<FJsonObject> Result = MakeShared<FJsonObject>();
		Result->SetStringField(TEXT("map"), MapName);
		Result->SetStringField(TEXT("asset"), AssetPath);
		Result->SetBoolField(TEXT("ok"), false);
		Result->SetBoolField(TEXT("saved"), false);
		auto WriteResult = [&Result, &ResPath]()
		{
			FString ResultJson;
			auto Writer = TJsonWriterFactory<>::Create(&ResultJson);
			if (FJsonSerializer::Serialize(Result, Writer)
				&& FFileHelper::SaveStringToFile(ResultJson, *ResPath, FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM))
				return true;
			UE_LOG(LogTemp, Error, TEXT("PBDeployISM: cannot write report %s"), *ResPath);
			return false;
		};
		if (!WriteResult()) continue;
		FString ExportRaw;
		if (!FFileHelper::LoadFileToString(ExportRaw, *ExportPath))
		{
			UE_LOG(LogTemp, Error, TEXT("PBDeployISM: cannot read export %s"), *ExportPath);
			continue;
		}
		TSharedPtr<FJsonObject> Export;
		{
			TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(ExportRaw);
			if (!FJsonSerializer::Deserialize(Reader, Export) || !Export.IsValid())
			{
				UE_LOG(LogTemp, Error, TEXT("PBDeployISM: bad export json %s"), *ExportPath);
				continue;
			}
		}
		const TArray<TSharedPtr<FJsonValue>>* ItemList = nullptr;
		if (!Export->TryGetArrayField(TEXT("items"), ItemList) || !ItemList ||
			ItemList->ContainsByPredicate([](const TSharedPtr<FJsonValue>& V) { return !V.IsValid() || !V->AsObject().IsValid(); }))
		{
			UE_LOG(LogTemp, Error, TEXT("PBDeployISM: invalid items array %s"), *ExportPath);
			continue;
		}
		const TArray<TSharedPtr<FJsonValue>>& Items = *ItemList;

		// group static_mesh items by resolved mesh
		TMap<FString, TArray<TSharedPtr<FJsonValue>>> Resolved;
		int32 Missing = 0, Expected = 0;
		for (const TSharedPtr<FJsonValue>& IV : Items)
		{
			TSharedPtr<FJsonObject> It = IV->AsObject();
			if (It->GetStringField(TEXT("kind")) != TEXT("static_mesh"))
			{
				continue;
			}
			++Expected;
			FString Mesh;
			It->TryGetStringField(TEXT("mesh"), Mesh);
			if (Mesh.IsEmpty())
			{
				const FString Cls = It->GetStringField(TEXT("actor_cls"));
				const TSharedPtr<FJsonObject>* R = nullptr;
				if (BPT->TryGetObjectField(Cls, R) && R && R->IsValid())
				{
					(*R)->TryGetStringField(TEXT("mesh"), Mesh);
				}
			}
			if (Mesh.IsEmpty())
			{
				++Missing;
				continue;
			}
			Resolved.FindOrAdd(Mesh).Add(IV);
		}

		// fresh world bound to the rebuilt asset package (pure Engine API, no editor modules)
		UPackage* MapPkg = CreatePackage(*AssetPath);
		UWorld* World = UWorld::CreateWorld(EWorldType::Game, false, NAME_None, MapPkg, false);
		if (!World)
		{
			UE_LOG(LogTemp, Error, TEXT("PBDeployISM: CreateWorld failed for %s"), *MapName);
			continue;
		}

		int32 Spawned = 0, IsmcGroups = 0, Placeholders = 0, Lights = 0;
		for (const TPair<FString, TArray<TSharedPtr<FJsonValue>>>& G : Resolved)
		{
			const FString& MeshPath = G.Key;
			bool bPlaceholder = false;
			UStaticMesh* Mesh = LoadMeshOrCube(MeshPath, bPlaceholder);
			if (!Mesh)
			{
				UE_LOG(LogTemp, Error, TEXT("PBDeployISM: mesh and fallback missing for %s"), *MeshPath);
				continue;
			}
			if (bPlaceholder)
			{
				++Placeholders;
			}
			const FVector Origin = VecFromJson(G.Value[0]->AsObject()->GetArrayField(TEXT("loc")));
			// NOTE: must NOT be RF_Transient: SavePackage skips transient objects (SavePackage.cpp:227/238),
			// which previously made the deployed ISM actors silently disappear from the saved .umap
			// (deploy said spawned=37488/saved=1 but the map only had Level+nav). Default spawn flags are saved normally.
			FActorSpawnParameters SP;
			AStaticMeshActor* Owner = World->SpawnActor<AStaticMeshActor>(
				AStaticMeshActor::StaticClass(), Origin, FRotator::ZeroRotator, SP);
			if (!Owner)
			{
				continue;
			}
			Owner->SetActorLabel(FString::Printf(TEXT("ISM_%s_%d"),
				*MeshPath.RightChop(MeshPath.Find(TEXT(".")) + 1).Left(48), G.Value.Num()));
			FName CompName = MakeUniqueObjectName(Owner, UInstancedStaticMeshComponent::StaticClass(),
				FName(*FString::Printf(TEXT("ISC_%d_%s"), IsmcGroups,
					*MeshPath.RightChop(MeshPath.Find(TEXT(".")) + 1).Left(40))));
			UInstancedStaticMeshComponent* ISMC = NewObject<UInstancedStaticMeshComponent>(Owner, CompName);
			ISMC->SetStaticMesh(Mesh);
			ISMC->SetMobility(EComponentMobility::Movable);
			ISMC->CreationMethod = EComponentCreationMethod::Instance;
			Owner->AddInstanceComponent(ISMC);
			ISMC->RegisterComponent();
			int32 Count = 0;
			for (const TSharedPtr<FJsonValue>& It : G.Value)
			{
				const TArray<TSharedPtr<FJsonValue>>& Loc = It->AsObject()->GetArrayField(TEXT("loc"));
				const TArray<TSharedPtr<FJsonValue>>& Rot = It->AsObject()->GetArrayField(TEXT("rot"));
				const TArray<TSharedPtr<FJsonValue>>& Scl = It->AsObject()->GetArrayField(TEXT("scale"));
				const FTransform Xf(
					FRotator(FMath::DegreesToRadians(Rot.Num() > 0 ? Rot[0]->AsNumber() : 0.0),
					         FMath::DegreesToRadians(Rot.Num() > 1 ? Rot[1]->AsNumber() : 0.0),
					         FMath::DegreesToRadians(Rot.Num() > 2 ? Rot[2]->AsNumber() : 0.0)),
					VecFromJson(Loc),
					Scl.Num() >= 3 ? FVector(Scl[0]->AsNumber(), Scl[1]->AsNumber(), Scl[2]->AsNumber())
					               : FVector(1, 1, 1));
				if (ISMC->AddInstance(Xf) != INDEX_NONE) ++Count;
			}
			++IsmcGroups;
			Spawned += Count;
		}
		for (const TSharedPtr<FJsonValue>& IV : Items)
		{
			if (IV->AsObject()->GetStringField(TEXT("kind")) == TEXT("light"))
			{
				++Lights;
			}
		}

		// save the world to .umap
		IFileManager::Get().MakeDirectory(*FPaths::GetPath(MapFilename), true);
		const bool bSaved = UPackage::SavePackage(MapPkg, World, RF_Public | RF_Standalone, *MapFilename, GError, nullptr, 0, false);
		const bool bOk = bSaved && Spawned == Expected && Placeholders == 0;
		Result->SetBoolField(TEXT("ok"), bOk);
		Result->SetNumberField(TEXT("expected"), Expected);
		Result->SetNumberField(TEXT("spawned"), Spawned);
		Result->SetNumberField(TEXT("ismc_groups"), IsmcGroups);
		Result->SetNumberField(TEXT("placeholders"), Placeholders);
		Result->SetNumberField(TEXT("lights_pending"), Lights);
		Result->SetNumberField(TEXT("missing"), Missing);
		Result->SetBoolField(TEXT("saved"), bSaved);
		if (!WriteResult()) continue;
		if (!bOk)
		{
			UE_LOG(LogTemp, Error, TEXT("PBDeployISM: failed %s saved=%d spawned=%d/%d placeholders=%d missing=%d"),
				*MapName, bSaved ? 1 : 0, Spawned, Expected, Placeholders, Missing);
			continue;
		}
		++TotalOk;
		UE_LOG(LogTemp, Display, TEXT("PBDeployISM: %s ok spawned=%d groups=%d placeholders=%d lights=%d missing=%d saved=%d"),
			*MapName, Spawned, IsmcGroups, Placeholders, Lights, Missing, bSaved ? 1 : 0);
	}
	UE_LOG(LogTemp, Display, TEXT("PBDeployISM: ALL-DONE ok=%d total=%d"), TotalOk, Jobs->Num());
	return TotalOk == Jobs->Num() ? 0 : 1;
#endif
}
