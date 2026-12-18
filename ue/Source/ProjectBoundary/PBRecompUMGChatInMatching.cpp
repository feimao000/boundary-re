// E-stage port of BP class UMG_Chat_InMatching_C (from K2 rewrite / SDK type map).
#include "PBRecompUMGChatInMatching.h"

#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

void UUMG_Chat_InMatching_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_UMG_Chat_InMatching(188)
	ExecuteUbergraph_UMG_Chat_InMatching(188);
}

void UUMG_Chat_InMatching_C::OnStateNameChange(FName StateName)
{
	K2Node_CustomEvent_StateName = StateName;
	ExecuteUbergraph_UMG_Chat_InMatching(10);
}

void UUMG_Chat_InMatching_C::ExecuteUbergraph_UMG_Chat_InMatching(int32 EntryPoint)
{
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;

	switch (EntryPoint)
	{
	case 10: goto L_10;
	case 188: goto L_188;
	default: return;
	}

L_10:
	// visible in InGameMenu / RoleSelection states, SelfHitTestInvisible otherwise
	if (K2Node_CustomEvent_StateName == FName(TEXT("InGameMenu")) || K2Node_CustomEvent_StateName == FName(TEXT("RoleSelection")))
	{
		SetVisibility(ESlateVisibility::Collapsed);
	}
	else
	{
		SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	}
	goto L_357;

L_188:
	{
		APlayerController* CallFunc_GetPlayerController_ReturnValue = UGameplayStatics::GetPlayerController(this, 0);
		APBPlayerController* K2Node_DynamicCast_AsPBPlayer_Controller = Cast<APBPlayerController>(CallFunc_GetPlayerController_ReturnValue);
		bool K2Node_DynamicCast_bSuccess = (K2Node_DynamicCast_AsPBPlayer_Controller != nullptr);
		if (!K2Node_DynamicCast_bSuccess) goto L_357;
		K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("OnStateNameChange")));
		// SDK field is a multicast delegate; approximated as TArray<FScriptDelegate> (see PBGenerated patch #11).
		// OnStateNameChange must be a UFUNCTION for BindUFunction - it is declared below.
		K2Node_DynamicCast_AsPBPlayer_Controller->OnStateNameChange.Add(K2Node_CreateDelegate_OutputDelegate);
	}

L_357:
	return;
}
