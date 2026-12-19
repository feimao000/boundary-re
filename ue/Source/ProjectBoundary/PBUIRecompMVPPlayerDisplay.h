// bp-b (task-10): K2 rewrite of BP class UMG_MVPPlayerDisplay_C
// (reliable asset: work/unpack_ui5/.../UI/MainMenu/FinalSettle/UMG_MVPPlayerDisplay.uasset).
// K2 ubergraph: [10] MVPPlayerInfo->SetPlayerInfo(MVPInfo, true); SVPPlayerInfo->SetPlayerInfo(SVPInfo, false);
// K2_SetMVPPlayerInfo -> ExecuteUbergraph(10).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompMVPPlayerDisplay.generated.h"

class UUMG_MVPPlayerInfo_C;

UCLASS()
class UUMG_MVPPlayerDisplay_C : public UPBAllPlayerSettleWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_MVPPlayerInfo_C* MVPPlayerInfo = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_MVPPlayerInfo_C* SVPPlayerInfo = nullptr;

	// BP struct members (FPlayerMatchResultInfo is not BlueprintType in PBGenerated.h -> plain members)
	FPlayerMatchResultInfo MVPInfo;
	FPlayerMatchResultInfo SVPInfo;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void K2_SetMVPPlayerInfo();

	void ExecuteUbergraph_UMG_MVPPlayerDisplay(int32 EntryPoint);
};
