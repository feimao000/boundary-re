// E-stage port of BP class PBLocalPlayer_BP (from K2 rewrite / SDK type map).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompStubs.h"
#include "PBRecompPBLocalPlayerBP.generated.h"

class UBlackFader_C;
class UCard_ConfirmPage_C;
class UUMG_Chat_InMatching_C;

UCLASS()
class UPBLocalPlayer_BP_C : public UPBLocalPlayer
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCard_ConfirmPage_C* ConfirmPage = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_Chat_InMatching_C* ChatWidget = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBlackFader_C* FaderWidget = nullptr;

	// persistent frame vars (were TU-static in the SDK test)
	bool K2Node_CustomEvent_bYes = false;
	float K2Node_Event_GoToMainMenuDelayTime = 0.0f;
	float K2Node_Event_GoToRangeDelayTime = 0.0f;
	float K2Node_Event_GoToShowRoomDelayTime = 0.0f;
	ESlateVisibility K2Node_Event_Visibility = ESlateVisibility::Visible;

	void ExecuteUbergraph_PBLocalPlayer_BP(int32 EntryPoint);
	void CustomEvent_0();
	void K2_UpdateChatUIVisibility(ESlateVisibility Visibility);
	void K2_GoToShowRoom(float GoToShowRoomDelayTime);
	void K2_GoToRange(float GoToRangeDelayTime);
	void K2_GoToMainMenu(float GoToMainMenuDelayTime);
	void K2_MatchHasEnded();
	void K2_MatchHasStarted();
	UFUNCTION(BlueprintCallable, Category="PBRecomp")
	void OnConfirmFromUI(bool bYES);
	void K2_SetConfirmPage();
	UBlackFader_C* Get_Fader_Widget();
};
