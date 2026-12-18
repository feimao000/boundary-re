// E-stage port of BP class PBLocalPlayer_BP (from K2 rewrite / SDK type map).
#include "PBRecompPBLocalPlayerBP.h"
#include "PBRecompStubs.h"
#include "PBRecompBlackFader.h"
#include "PBRecompUMGChatInMatching.h"
#include "PBRecompCardConfirmPage.h"

#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "GameFramework/PlayerController.h"

void UPBLocalPlayer_BP_C::CustomEvent_0()
{
	ExecuteUbergraph_PBLocalPlayer_BP(1115);
}

void UPBLocalPlayer_BP_C::K2_UpdateChatUIVisibility(ESlateVisibility Visibility)
{
	K2Node_Event_Visibility = Visibility;
	ExecuteUbergraph_PBLocalPlayer_BP(1065);
}

void UPBLocalPlayer_BP_C::K2_GoToShowRoom(float GoToShowRoomDelayTime)
{
	K2Node_Event_GoToShowRoomDelayTime = GoToShowRoomDelayTime;
	ExecuteUbergraph_PBLocalPlayer_BP(991);
}

void UPBLocalPlayer_BP_C::K2_GoToRange(float GoToRangeDelayTime)
{
	K2Node_Event_GoToRangeDelayTime = GoToRangeDelayTime;
	ExecuteUbergraph_PBLocalPlayer_BP(917);
}

void UPBLocalPlayer_BP_C::K2_GoToMainMenu(float GoToMainMenuDelayTime)
{
	K2Node_Event_GoToMainMenuDelayTime = GoToMainMenuDelayTime;
	ExecuteUbergraph_PBLocalPlayer_BP(843);
}

void UPBLocalPlayer_BP_C::K2_MatchHasEnded()
{
	ExecuteUbergraph_PBLocalPlayer_BP(838);
}

void UPBLocalPlayer_BP_C::K2_MatchHasStarted()
{
	ExecuteUbergraph_PBLocalPlayer_BP(833);
}

void UPBLocalPlayer_BP_C::OnConfirmFromUI(bool bYES)
{
	K2Node_CustomEvent_bYes = bYES;
	ExecuteUbergraph_PBLocalPlayer_BP(809);
}

void UPBLocalPlayer_BP_C::K2_SetConfirmPage()
{
	ExecuteUbergraph_PBLocalPlayer_BP(684);
}

UBlackFader_C* UPBLocalPlayer_BP_C::Get_Fader_Widget()
{
	UBlackFader_C* CallFunc_Create_ReturnValue = nullptr;
	CallFunc_Create_ReturnValue = (UBlackFader_C*)UWidgetBlueprintLibrary::Create(this, UBlackFader_C::StaticClass(), nullptr);
	FaderWidget = CallFunc_Create_ReturnValue;
	FaderWidget->PBAddWidgetToViewport(EWidgetContainerType::Loading, 0);
	return FaderWidget;
}

void UPBLocalPlayer_BP_C::ExecuteUbergraph_PBLocalPlayer_BP(int32 EntryPoint)
{
	bool CallFunc_IsValid_ReturnValue = false;
	bool CallFunc_IsValid_ReturnValue_2 = false;
	bool CallFunc_IsValid_ReturnValue_3 = false;
	APlayerController* CallFunc_GetPlayerController_ReturnValue = nullptr;
	UCard_ConfirmPage_C* CallFunc_Create_ReturnValue_2 = nullptr;
	UUMG_Chat_InMatching_C* CallFunc_Create_ReturnValue = nullptr;
	UBlackFader_C* CallFunc_Get_Fader_Widget_ReturnValue = nullptr;
	UBlackFader_C* CallFunc_Get_Fader_Widget_ReturnValue_2 = nullptr;
	UBlackFader_C* CallFunc_Get_Fader_Widget_ReturnValue_3 = nullptr;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_2;

	switch (EntryPoint)
	{
	case 684: goto L_684;
	case 809: goto L_809;
	case 833: goto L_833;
	case 838: goto L_838;
	case 843: goto L_843;
	case 917: goto L_917;
	case 991: goto L_991;
	case 1065: goto L_1065;
	case 1115: goto L_1115;
	default: return;
	}

L_10:
	OnlyCloseConfirmPage();
	CallFunc_IsValid_ReturnValue_3 = IsValid(ConfirmPage);
	if (!(CallFunc_IsValid_ReturnValue_3)) goto L_1120;
	ConfirmPage->RemoveFromParent();
	goto L_1120;

L_104:
	CallFunc_IsValid_ReturnValue = IsValid(ChatWidget);
	if (!(CallFunc_IsValid_ReturnValue)) goto L_1120;
	ChatWidget->RemoveFromParent();
	ChatWidget = nullptr;
	goto L_1120;

L_199:
	CallFunc_IsValid_ReturnValue_2 = IsValid(ConfirmPage);
	if (!(CallFunc_IsValid_ReturnValue_2)) goto L_278;
	ConfirmPage->RemoveFromParent();
L_278:
	CallFunc_GetPlayerController_ReturnValue = UGameplayStatics::GetPlayerController(this, 0);
	CallFunc_Create_ReturnValue_2 = (UCard_ConfirmPage_C*)UWidgetBlueprintLibrary::Create(this, UCard_ConfirmPage_C::StaticClass(), CallFunc_GetPlayerController_ReturnValue);
	ConfirmPage = CallFunc_Create_ReturnValue_2;
	ConfirmPage->AddToViewport(0);
	K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(this, FName(TEXT("OnConfirmFromUI")));
	ConfirmPage->Set_Info(CurrentConfirmInfo.Title, CurrentConfirmInfo.Description, CurrentConfirmInfo.ConfirmButtonText, CurrentConfirmInfo.CancleButtonText, CurrentConfirmInfo.bOnlyYesButton, CurrentConfirmInfo.bBackgroundToNo, CurrentConfirmInfo.bShouldHanleFocus, K2Node_CreateDelegate_OutputDelegate_2);
	K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("CustomEvent_1")));
	ConfirmPage->JustClose.Add(K2Node_CreateDelegate_OutputDelegate);
	goto L_1120;

L_684:
	goto L_199;

L_689:
	CallFunc_Create_ReturnValue = (UUMG_Chat_InMatching_C*)UWidgetBlueprintLibrary::Create(this, UUMG_Chat_InMatching_C::StaticClass(), nullptr);
	ChatWidget = CallFunc_Create_ReturnValue;
	ChatWidget->PBAddWidgetToViewport(EWidgetContainerType::InGameMenu, 0);
	goto L_1120;

L_809:
	ClickButton(K2Node_CustomEvent_bYes);
	goto L_1120;

L_833:
	goto L_689;

L_838:
	goto L_104;

L_843:
	CallFunc_Get_Fader_Widget_ReturnValue = Get_Fader_Widget();
	CallFunc_Get_Fader_Widget_ReturnValue->Fade(K2Node_Event_GoToMainMenuDelayTime);
	goto L_1120;

L_917:
	CallFunc_Get_Fader_Widget_ReturnValue_2 = Get_Fader_Widget();
	CallFunc_Get_Fader_Widget_ReturnValue_2->Fade(K2Node_Event_GoToRangeDelayTime);
	goto L_1120;

L_991:
	CallFunc_Get_Fader_Widget_ReturnValue_3 = Get_Fader_Widget();
	CallFunc_Get_Fader_Widget_ReturnValue_3->Fade(K2Node_Event_GoToShowRoomDelayTime);
	goto L_1120;

L_1065:
	ChatWidget->SetVisibility(K2Node_Event_Visibility);
	goto L_1120;

L_1115:
	goto L_10;

L_1120:
	return;
}
