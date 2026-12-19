// bp-b (task-10): K2 rewrite of BP class UMG_DoubleScoreState_C
// (reliable asset: work/unpack_ui5/.../UI/InGameWidget/MatchState/UMG_DoubleScoreState.uasset).
// K2:
//   Construct -> 10: TextBlock_Message->SetText(MessageText)
//   Tick -> 60: GetGameState -> Cast<PBGameState>; if valid:
//       RemainingTime <= 0 -> RemoveFromParent()
//       else Min = RemainingTime/60; Sec = RemainingTime%60;
//            Min text    = Conv_StringToText(Conv_IntToString(Min/10) ++ Conv_IntToString(Min%10))
//            Second text = Conv_StringToText(Conv_IntToString(Sec/10) ++ Conv_IntToString(Sec%10))
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompDoubleScoreState.generated.h"

class UCommonTextBlock;

UCLASS()
class UUMG_DoubleScoreState_C : public UPBMessageBaseWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCommonTextBlock* TextBlock_Message = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCommonTextBlock* TextBlock_CountDown_Min = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCommonTextBlock* TextBlock_CountDown_Second = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText MessageText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Min = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Sec = 0;

	// BP persistent frame vars (Tick event)
	FGeometry K2Node_Event_MyGeometry;
	float K2Node_Event_InDeltaTime = 0.0f;

	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	void ExecuteUbergraph_UMG_DoubleScoreState(int32 EntryPoint);
};
