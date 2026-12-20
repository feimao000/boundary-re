// PBDeployISMBPLib.h -- native ISMC deployment into the CURRENT editor world.
// Python (4.27) cannot construct FInstancedStaticMeshInstanceData, so instances travel
// as JSON and this native side spawns the ISMC + AddInstance loop. Python owns
// new_level/save_current_level (no UnrealEd dependency needed here).
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "PBDeployISMBPLib.generated.h"

UCLASS()
class UPBDeployISMBPLib : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	// InstancesJson: [ [x,y,z, pitch,yaw,roll, sx,sy,sz], ... ]  (UE units, degrees)
	// Spawns one StaticMeshActor owner + UInstancedStaticMeshComponent in the current
	// editor world, adds every instance, registers. Returns spawned count.
	UFUNCTION(BlueprintCallable, Category = "PBDeploy")
	static int32 PBDeployISMInstances(const FString& MeshPath, const FString& InstancesJsonPath);

	// Loads a mesh asset with fallback to the engine cube; returns object path or "NONE".
	UFUNCTION(BlueprintCallable, Category = "PBDeploy")
	static FString PBResolveMesh(const FString& MeshPath);
};
