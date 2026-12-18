// E-stage port of BP class PBPlayerController_Range_BP (from K2 rewrite / SDK type map).
#include "PBRecompPBPlayerControllerRangeBP.h"
#include "PBRecompStubs.h"
#include "PBRecompFLPlaySoundFunction.h"
#include "PBRecompPBMainMenuManagerBP.h"
#include "PBRecompUMGCommonSettingInRange.h"
#include "PBRecompUMGCommonSetting.h"
#include "PBRecompUMGHitTargetFeedbackFork.h"

#include "Subsystems/SubsystemBlueprintLibrary.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"

void APBPlayerController_Range_BP_C::K2_InputKeyToExitRange()
{
	// BP stub: ExecuteUbergraph_PBPlayerController_Range_BP(213)
	ExecuteUbergraph_PBPlayerController_Range_BP(213);
}

void APBPlayerController_Range_BP_C::K2_ToggleSettingPanel()
{
	// BP stub: ExecuteUbergraph_PBPlayerController_Range_BP(208)
	ExecuteUbergraph_PBPlayerController_Range_BP(208);
}

void APBPlayerController_Range_BP_C::PBPlayerController_Range_BP_AutoGenFunc()
{
	// BP guarantees SettingPanel is its compiled sub-widget; the C++ port leaves it null until wired.
	if (SettingPanel)
	{
		SettingPanel->SetVisibility(ESlateVisibility::Collapsed);
	}
	UWidgetBlueprintLibrary::SetInputMode_GameOnly(this);
	bShowMouseCursor = false;
}

void APBPlayerController_Range_BP_C::ExecuteUbergraph_PBPlayerController_Range_BP(int32 EntryPoint)
{
	UPBCustomizeUIManager_BP_C* CallFunc_GetLocalPlayerSubsystem_ReturnValue = nullptr;
	UPBMainMenuManager_BP_C* CallFunc_GetLocalPlayerSubsystem_ReturnValue_2 = nullptr;

	switch (EntryPoint)
	{
	case 208: goto L_208;
	case 213: goto L_213;
	default: return;
	}

L_10:
	// BP guarantees the LocalPlayer subsystem exists; the C++ port has no LocalPlayer context in smoke -> guard.
	CallFunc_GetLocalPlayerSubsystem_ReturnValue = Cast<UPBCustomizeUIManager_BP_C>(USubsystemBlueprintLibrary::GetLocalPlayerSubsystem(this, UPBCustomizeUIManager_BP_C::StaticClass()));
	if (CallFunc_GetLocalPlayerSubsystem_ReturnValue)
	{
		CallFunc_GetLocalPlayerSubsystem_ReturnValue->ExitRange(1.0f);
	}
	goto L_248;

L_82:
	UFL_PlaySoundFunction_C::TriggerEventUISound(FName(TEXT("UI_Switch_ToSetting")), this);
	CallFunc_GetLocalPlayerSubsystem_ReturnValue_2 = Cast<UPBMainMenuManager_BP_C>(USubsystemBlueprintLibrary::GetLocalPlayerSubsystem(this, UPBMainMenuManager_BP_C::StaticClass()));
	if (CallFunc_GetLocalPlayerSubsystem_ReturnValue_2)
	{
		CallFunc_GetLocalPlayerSubsystem_ReturnValue_2->PushInGameMenu(UUMG_CommonSetting_InRange_C::StaticClass());
	}
	goto L_248;

L_208:
	goto L_82;

L_213:
	if (!(IsExitingRange)) goto L_232;
	goto L_248;

L_232:
	IsExitingRange = true;
	goto L_10;

L_248:
	return;
}


