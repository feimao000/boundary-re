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
#include "Editor.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "UObject/Package.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonReader.h"
#include "Dom/JsonObject.h"

UPBDeployISMCommandlet::UPBDeployISMCommandlet(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	LogToConsole = true;
}

static UStaticMesh* LoadMeshOrCube(const FString& MeshPath)
{
	if (UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, *MeshPath))
	{
		return Mesh;
	}
	return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
}

static FVector VecFromJson(const TArray<TSharedPtr<FJsonValue>>& Arr)
{
	return Arr.Num() >= 3 ? FVector(Arr[0]->AsNumber(), Arr[1]->AsNumber(), Arr[2]->AsNumber())
	                      : FVector::ZeroVector;
}

int32 UPBDeployISMCommandlet::Main(const FString& Params)
{
	FString ConfigPath, OutDir = TEXT("C:/Users/33735/Desktop/Daily/RE/out/levels_work/deploy_results"), BPTable;
	FParse::Value(*Params, TEXT("Config="), ConfigPath);
	FParse::Value(*Params, TEXT("OutDir="), OutDir);
	FParse::Value(*Params, TEXT("BPTable="), BPTable);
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
		if (!FJsonSerializer::Deserialize(Reader, CfgRoot))
		{
			UE_LOG(LogTemp, Error, TEXT("PBDeployISM: bad config json"));
			return 2;
		}
	}
	const TArray<TSharedPtr<FJsonValue>> Jobs = CfgRoot->GetArrayField(TEXT("jobs"));

	FString BPTableRaw;
	if (!FFileHelper::LoadFileToString(BPTableRaw, *BPTable))
	{
		UE_LOG(LogTemp, Error, TEXT("PBDeployISM: cannot read bp table %s"), *BPTable);
		return 2;
	}
	TSharedPtr<FJsonObject> BPT;
	{
		TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(BPTableRaw);
		FJsonSerializer::Deserialize(Reader, BPT);
	}

	IFileManager::Get().MakeDirectory(*OutDir, true);
	int32 TotalOk = 0;
	for (const TSharedPtr<FJsonValue>& JV : Jobs)
	{
		TSharedPtr<FJsonObject> Job = JV->AsObject();
		const FString MapName = Job->GetStringField(TEXT("map"));
		const FString AssetPath = Job->GetStringField(TEXT("asset"));
		const FString ExportPath = Job->GetStringField(TEXT("json"));

		FString ExportRaw;
		if (!FFileHelper::LoadFileToString(ExportRaw, *ExportPath))
		{
			UE_LOG(LogTemp, Error, TEXT("PBDeployISM: cannot read export %s"), *ExportPath);
			continue;
		}
		TSharedPtr<FJsonObject> Export;
		{
			TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(ExportRaw);
			if (!FJsonSerializer::Deserialize(Reader, Export))
			{
				UE_LOG(LogTemp, Error, TEXT("PBDeployISM: bad export json %s"), *ExportPath);
				continue;
			}
		}
		const TArray<TSharedPtr<FJsonValue>>& Items = Export->GetArrayField(TEXT("items"));

		// group static_mesh items by resolved mesh
		TMap<FString, TArray<TSharedPtr<FJsonValue>>> Resolved;
		int32 Missing = 0;
		for (const TSharedPtr<FJsonValue>& IV : Items)
		{
			TSharedPtr<FJsonObject> It = IV->AsObject();
			if (It->GetStringField(TEXT("kind")) != TEXT("static_mesh"))
			{
				continue;
			}
			FString Mesh = It->GetStringField(TEXT("mesh"));
			if (Mesh.IsEmpty())
			{
				const FString Cls = It->GetStringField(TEXT("actor_cls"));
				const TSharedPtr<FJsonObject>& R = BPT->GetObjectField(Cls);
				if (R.IsValid())
				{
					Mesh = R->GetStringField(TEXT("mesh"));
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
			UStaticMesh* Mesh = LoadMeshOrCube(MeshPath);
			const bool bPlaceholder = Mesh->GetPathName().Contains(TEXT("BasicShapes"));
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
				ISMC->AddInstance(Xf);
				++Count;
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
		FString MapFilename = FPackageName::LongPackageNameToFilename(AssetPath, FPackageName::GetMapPackageExtension());
		IFileManager::Get().MakeDirectory(*FPaths::GetPath(MapFilename), true);
		const bool bSaved = UPackage::SavePackage(MapPkg, World, RF_Public | RF_Standalone, *MapFilename, GError, nullptr, 0, false);

		const FString ResultJson = FString::Printf(
			TEXT("{\"map\":\"%s\",\"ok\":%s,\"spawned\":%d,\"ismc_groups\":%d,\"placeholders\":%d,"
			     "\"lights_pending\":%d,\"missing\":%d,\"saved\":%s}"),
			*MapName, TEXT("true"), Spawned, IsmcGroups, Placeholders, Lights, Missing,
			bSaved ? TEXT("true") : TEXT("false"));
		const FString ResPath = OutDir / (MapName.Replace(TEXT("/"), TEXT("__")) + TEXT(".json"));
		FFileHelper::SaveStringToFile(ResultJson, *ResPath);
		++TotalOk;
		UE_LOG(LogTemp, Display, TEXT("PBDeployISM: %s ok spawned=%d groups=%d placeholders=%d lights=%d missing=%d saved=%d"),
			*MapName, Spawned, IsmcGroups, Placeholders, Lights, Missing, bSaved ? 1 : 0);
	}
	UE_LOG(LogTemp, Display, TEXT("PBDeployISM: ALL-DONE ok=%d"), TotalOk);
	return 0;
}
