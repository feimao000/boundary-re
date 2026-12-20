// PBDeployISMBPLib.cpp -- native ISMC deployment (see header).
#include "PBDeployISMBPLib.h"

#include "Engine/World.h"
#include "Engine/Engine.h"
#include "Engine/StaticMeshActor.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/CollisionProfile.h"
#include "Misc/FileHelper.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonReader.h"
#include "Dom/JsonObject.h"
#include "UObject/Package.h"

FString UPBDeployISMBPLib::PBResolveMesh(const FString& MeshPath)
{
	UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, *MeshPath);
	if (Mesh)
	{
		return Mesh->GetPathName();
	}
	UStaticMesh* Placeholder = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	return Placeholder ? Placeholder->GetPathName() : TEXT("NONE");
}

int32 UPBDeployISMBPLib::PBDeployISMInstances(const FString& MeshPath, const FString& InstancesJsonPath)
{
	UWorld* World = nullptr;
	if (GEngine)
	{
		for (FWorldContext Ctx : GEngine->GetWorldContexts())
		{
			if (Ctx.World() && (Ctx.WorldType == EWorldType::Editor || Ctx.WorldType == EWorldType::Game))
			{
				World = Ctx.World();
				break;
			}
		}
	}
	if (!World)
	{
		return -1;
	}

	FString JsonRaw;
	if (!FFileHelper::LoadFileToString(JsonRaw, *InstancesJsonPath))
	{
		return -2;
	}
	TArray<TSharedPtr<FJsonValue>> Inst;
	{
		TSharedPtr<FJsonObject> Root = MakeShared<FJsonObject>();
		TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonRaw);
		if (!FJsonSerializer::Deserialize(Reader, Root) || !Root->HasField(TEXT("instances")))
		{
			return -3;
		}
		Inst = Root->GetArrayField(TEXT("instances"));
	}
	if (Inst.Num() == 0)
	{
		return 0;
	}

	UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, *MeshPath);
	if (!Mesh)
	{
		Mesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	}
	if (!Mesh)
	{
		return -4;
	}

	const FVector Origin = [&]()
	{
		const TArray<TSharedPtr<FJsonValue>>& T = Inst[0]->AsObject()->GetArrayField(TEXT("trs"));
		return T.Num() >= 3 ? FVector(T[0]->AsNumber(), T[1]->AsNumber(), T[2]->AsNumber()) : FVector::ZeroVector;
	}();

	FActorSpawnParameters SpawnParams;
	SpawnParams.ObjectFlags |= RF_Transient;
	AStaticMeshActor* Owner = World->SpawnActor<AStaticMeshActor>(
		AStaticMeshActor::StaticClass(), Origin, FRotator::ZeroRotator, SpawnParams);
	if (!Owner)
	{
		return -5;
	}
	FString Label = MeshPath;
	Label.RightChopInline(Label.Find(TEXT("."), ESearchCase::IgnoreCase) + 1);
	Owner->SetActorLabel(FString::Printf(TEXT("ISM_%s_%d"), *Label.Left(48), Inst.Num()));

	UInstancedStaticMeshComponent* ISMC = NewObject<UInstancedStaticMeshComponent>(
		Owner, *FString::Printf(TEXT("ISC_%s_%d"), *Label.Left(40), Inst.Num()));
	ISMC->SetStaticMesh(Mesh);
	ISMC->SetMobility(EComponentMobility::Movable);
	ISMC->SetFlags(RF_Transient);
	Owner->AddInstanceComponent(ISMC);
	ISMC->RegisterComponent();

	int32 Count = 0;
	for (const TSharedPtr<FJsonValue>& IV : Inst)
	{
		const TArray<TSharedPtr<FJsonValue>>& T = IV->AsObject()->GetArrayField(TEXT("trs"));
		if (T.Num() < 9)
		{
			continue;
		}
		const FVector Loc(T[0]->AsNumber(), T[1]->AsNumber(), T[2]->AsNumber());
		const FRotator Rot(T[3]->AsNumber(), T[4]->AsNumber(), T[5]->AsNumber());
		const FVector Scale(T[6]->AsNumber(), T[7]->AsNumber(), T[8]->AsNumber());
		ISMC->AddInstance(FTransform(Rot, Loc, Scale));
		++Count;
	}
	return Count;
}
