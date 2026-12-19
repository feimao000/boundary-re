// bp-b (task-10): K2 rewrite of BP class UMG_FlagResetCountDown_C
// (reliable asset: work/unpack_ui5/ProjectBoundary/Content/UI/Indicator/UMG_FlagResetCountDown.uasset).
// K2 ubergraph entry map: Tick -> 10 (reads ResetingFlag->ResetRemainingTime and prints it as
// "0.###" text into TextBlock_ResetTime).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompFlagResetCountDown.generated.h"

class UCommonTextBlock;
class APBFlag;

UCLASS()
class UUMG_FlagResetCountDown_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	// BP member: the flag actor whose reset timer is shown (native APBFlag::ResetRemainingTime)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APBFlag* ResetingFlag = nullptr;

	// BP sub-widget
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCommonTextBlock* TextBlock_ResetTime = nullptr;

	// BP persistent frame vars (Tick event)
	FGeometry K2Node_Event_MyGeometry;
	float K2Node_Event_InDeltaTime = 0.0f;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	void ExecuteUbergraph_UMG_FlagResetCountDown(int32 EntryPoint);
};
