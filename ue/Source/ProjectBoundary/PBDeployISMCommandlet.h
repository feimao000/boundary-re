// PBDeployISMCommandlet.h -- native deployment of BP ISM instances into rebuilt maps.
// Replaces the Python ISMC route (4.27.2 Python lacks FInstancedStaticMeshInstanceData).
// Runs: UE4Editor-Cmd <project> -run=PBDeployISM -Config=<b3 config json> -BPTable=<json> -OutDir=<dir>
#pragma once

#include "CoreMinimal.h"
#include "Commandlets/Commandlet.h"
#include "PBDeployISMCommandlet.generated.h"

UCLASS()
class UPBDeployISMCommandlet : public UCommandlet
{
	GENERATED_BODY()
public:
	UPBDeployISMCommandlet(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	virtual int32 Main(const FString& Params) override;
};
