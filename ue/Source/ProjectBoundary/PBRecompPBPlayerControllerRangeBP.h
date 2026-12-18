// E-stage port of BP class PBPlayerController_Range_BP (from K2 rewrite / SDK type map).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompStubs.h"
#include "PBRecompPlayerControllerBP.h"
#include "PBRecompPBPlayerControllerRangeBP.generated.h"

class UBlackFader_C;
class UUMG_ShootingRangeWidget_C;
class UUMG_CommonSetting_C;
class UUMG_InGameUI_HitTargetFeedbackFork_C;

UCLASS()
class APBPlayerController_Range_BP_C : public APlayerController_BP_C
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBlackFader_C* FaderWidget = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_ShootingRangeWidget_C* ShootingRangePanel = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_CommonSetting_C* SettingPanel = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_InGameUI_HitTargetFeedbackFork_C* HitTargetFeedbackForkWidget = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsExitingRange = false;

	void ExecuteUbergraph_PBPlayerController_Range_BP(int32 EntryPoint);
	void K2_InputKeyToExitRange();
	void K2_ToggleSettingPanel();
	void PBPlayerController_Range_BP_AutoGenFunc();
};
