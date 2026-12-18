// E-stage port of BP class UMG_CommonSetting_C (from K2 rewrite / SDK type map).
#include "PBRecompUMGCommonSetting.h"
#include "PBRecompStubs.h"
#include "PBRecompFLPlaySoundFunction.h"
#include "PBRecompUMGSettingPageBase.h"
#include "PBRecompUMGSettingBase.h"

#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"
#include "Subsystems/SubsystemBlueprintLibrary.h"

void UUMG_CommonSetting_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_UMG_CommonSetting(10)
	ExecuteUbergraph_UMG_CommonSetting(10);
}

void UUMG_CommonSetting_C::NativePreConstruct()
{
	Super::NativePreConstruct();
	K2Node_Event_IsDesignTime = IsDesignTime();
	ExecuteUbergraph_UMG_CommonSetting(346);
}

void UUMG_CommonSetting_C::NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnRemovedFromFocusPath(InFocusEvent);
	K2Node_Event_InFocusEvent = InFocusEvent;
	ExecuteUbergraph_UMG_CommonSetting(438);
}

FReply UUMG_CommonSetting_C::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	Super::NativeOnKeyDown(InGeometry, InKeyEvent);
	// BP OnKeyDown checks PBOptions "Back" keys but never sets ReturnValue -> returns Unhandled
	return FReply::Unhandled();
}

void UUMG_CommonSetting_C::K2_HandleSave()          { ExecuteUbergraph_UMG_CommonSetting(663); }
void UUMG_CommonSetting_C::K2_HandleResetThisPage() { ExecuteUbergraph_UMG_CommonSetting(622); }
void UUMG_CommonSetting_C::K2_HandleExit()          { ExecuteUbergraph_UMG_CommonSetting(553); }
void UUMG_CommonSetting_C::K2_RestoreFocus()        { ExecuteUbergraph_UMG_CommonSetting(397); }
void UUMG_CommonSetting_C::BP_OnActivated()         { ExecuteUbergraph_UMG_CommonSetting(356); }

void UUMG_CommonSetting_C::OnShowControllerButtonSetting(bool bShowSetting)
{
	// BP: bShow ? SetVisibility(1) : SetVisibility(0)  (SDK enum: 1=Collapsed, 0=Visible)
	SetVisibility(bShowSetting ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
}

void UUMG_CommonSetting_C::BackToPreviousPage()
{
	// empty in the BP
}

void UUMG_CommonSetting_C::IsMainMenu()
{
	AGameModeBase* GM = UGameplayStatics::GetGameMode(this);
	APBGameMode_Menu* AsMenu = Cast<APBGameMode_Menu>(GM);
	bIsMainMenu = (AsMenu != nullptr);
}

void UUMG_CommonSetting_C::InitButtonTips()
{
	bool bIsMainMenuOut = false;
	IsMainMenu();
	bIsMainMenuOut = bIsMainMenu;
	if (!bIsMainMenuOut) return;
	SetVisibility(ESlateVisibility::Collapsed); // SetVisibility(1)
}

void UUMG_CommonSetting_C::ShowWidget()
{
	SetVisibility(ESlateVisibility::Visible); // SetVisibility(0)
	if (UMG_SettingBase_3) UMG_SettingBase_3->SetFocus();
}

void UUMG_CommonSetting_C::RestoreFocus()
{
	UWidget* Active = (UMG_SettingBase_3 && UMG_SettingBase_3->SettingSwitcher) ? UMG_SettingBase_3->SettingSwitcher->GetActiveWidget() : nullptr;
	UUMG_SettingPageBase_C* Page = Cast<UUMG_SettingPageBase_C>(Active);
	if (Page)
	{
		Page->InitializeFocus();
	}
}

void UUMG_CommonSetting_C::ReturnPrevious()
{
	FScriptDelegate D;
	D.BindUFunction(this, FName(TEXT("ReturnToPreviousEvent")));
	// BP: K2_SetTimerDelegate(delegate, 0.2f, false, 0, 0)
	FTimerDynamicDelegate TimerD;
	TimerD.BindUFunction(this, FName(TEXT("ReturnToPreviousEvent")));
	UKismetSystemLibrary::K2_SetTimerDelegate(TimerD, 0.2f, false, 0.0f, 0.0f);
}

void UUMG_CommonSetting_C::ReturnToPreviousEvent()
{
	if (UPBMainMenuManager* Mgr = Cast<UPBMainMenuManager>(USubsystemBlueprintLibrary::GetLocalPlayerSubsystem(this, UPBMainMenuManager::StaticClass())))
	{
		Mgr->ReturnPrevious(this);
	}
	if (UPBMainMenuManager* Mgr2 = Cast<UPBMainMenuManager>(USubsystemBlueprintLibrary::GetLocalPlayerSubsystem(this, UPBMainMenuManager::StaticClass())))
	{
		Mgr2->InGameReturnPrevious(this);
	}
}

void UUMG_CommonSetting_C::ExecuteUbergraph_UMG_CommonSetting(int32 EntryPoint)
{
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_2;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_3;

	switch (EntryPoint)
	{
	case 10:  goto L_10;   // Construct: (un)bind controller-button-setting + try-back delegates
	case 271: goto L_271;  // HandleSave inner: TrySave
	case 322: goto L_322;  // RestoreFocus
	case 346: goto L_668;  // PreConstruct branch (empty)
	case 351: goto L_308;  // K2_RestoreFocus override: RestoreFocus
	case 356: goto L_356;  // BP_OnActivated: InitializeSwitcher
	case 397: goto L_397;  // K2_RestoreFocus: RestoreFocus
	case 438: goto L_438;  // OnRemovedFromFocusPath: refocus if focus-loss had a cause
	case 553: goto L_553;  // HandleExit: CheckNeedToSave(ReturnPrevious)
	case 622: goto L_622;  // HandleResetThisPage: CallNotifyShowReset
	case 663: goto L_663;  // HandleSave: goto TrySave
	default: return;
	}

L_10:
	// BP: remove then re-add OnShowControllerButtonSetting / OnTryBackEvent bindings on UMG_SettingBase_3
	K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("OnShowControllerButtonSetting")));
	if (UMG_SettingBase_3) UMG_SettingBase_3->OnShowControllerButtonSettingEvent.Remove(K2Node_CreateDelegate_OutputDelegate);
	K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("OnShowControllerButtonSetting")));
	if (UMG_SettingBase_3) UMG_SettingBase_3->OnShowControllerButtonSettingEvent.Add(K2Node_CreateDelegate_OutputDelegate);
	K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(this, FName(TEXT("BackToPreviousPage")));
	if (UMG_SettingBase_3) UMG_SettingBase_3->OnTryBackEvent.Remove(K2Node_CreateDelegate_OutputDelegate_2);
	K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(this, FName(TEXT("BackToPreviousPage")));
	if (UMG_SettingBase_3) UMG_SettingBase_3->OnTryBackEvent.Add(K2Node_CreateDelegate_OutputDelegate_2);
	goto L_668;

L_271:
	if (UMG_SettingBase_3) UMG_SettingBase_3->TrySave();
	goto L_668;

L_308:
	RestoreFocus();
	goto L_668;

L_322:
	RestoreFocus();
	goto L_668;

L_327:
	RestoreFocus();
	goto L_668;

L_356:
	if (UMG_SettingBase_3) UMG_SettingBase_3->InitializeSwitcher();
	goto L_327;

L_397:
	if (UMG_SettingBase_3) UMG_SettingBase_3->RestoreFocus();
	goto L_668;

L_438:
	{
		// BP: NotEqual_ByteByte(ConvertToBPFocusEvent(InFocusEvent).Cause, 0) - any non-zero cause
		if ((uint8)K2Node_Event_InFocusEvent.GetCause() != 0)
		{
			RestoreFocus();
		}
	}
	goto L_668;

L_553:
	K2Node_CreateDelegate_OutputDelegate_3.BindUFunction(this, FName(TEXT("ReturnPrevious")));
	if (UMG_SettingBase_3) UMG_SettingBase_3->CheckNeedToSave(K2Node_CreateDelegate_OutputDelegate_3);
	goto L_668;

L_622:
	if (UMG_SettingBase_3) UMG_SettingBase_3->CallNotifyShowReset();
	goto L_668;

L_663:
	goto L_271;

L_668:
	return;
}



