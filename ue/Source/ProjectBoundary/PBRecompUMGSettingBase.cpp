// F deep-water port of BP class UMG_SettingBase_C (K2 bytecode restored).
// Ubergraph entry map (PC -> semantics):
//   15  OnInitialized        -> BindSubPageBtnClick
//   30  K2_TryBack           -> OnTryBackEvent.Broadcast()
//   50  K2_ShowSaveConfirmPage -> ShowSaveConfirmPage()
//   65  K2_ShowResetConfirmPage -> ShowResetConfirmPage()
//   80  K2_SwitchPageTab     -> bToLeft ? ActivatePreviousWidget(false) : ActivateNextWidget(false)
//   162 MainSwitcher PBOnWidgetSwich -> HandleLeaveOptionList + focus page + SetGameData(if index changed)
//   517 UMG_SettingGraphics activation 1 -> OnGraphicsSettingsActivatedChanged.Broadcast(true)
//   538 UMG_SettingGraphics activation 2 -> Broadcast(false)
//   559 end
#include "PBRecompUMGSettingBase.h"
#include "PBRecompUMGSettingPageBase.h"
#include "PBRecompSettingDeps.h"

#include "Blueprint/UserWidget.h"
#include "CommonActivatableWidgetSwitcher.h"
#include "Components/Widget.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Subsystems/SubsystemBlueprintLibrary.h"
#include "Engine/Engine.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBRecompSettingBase, Log, All);

void UUMG_SettingBase_C::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	ExecuteUbergraph_UMG_SettingBase(15);
}

// ---- broadcast helpers (TArray<FScriptDelegate> approximation) ----

void UUMG_SettingBase_C::BroadcastOnShowControllerButtonSettingEvent(bool bShow)
{
	struct FParams { bool bShow; } P{ bShow };
	for (FScriptDelegate& D : OnShowControllerButtonSettingEvent)
	{
		if (D.IsBound()) D.ProcessDelegate<UObject>(&P);
	}
}

void UUMG_SettingBase_C::BroadcastOnTryBackEvent()
{
	for (FScriptDelegate& D : OnTryBackEvent)
	{
		if (D.IsBound()) D.ProcessDelegate<UObject>(nullptr);
	}
}

void UUMG_SettingBase_C::BroadcastOnGraphicsSettingsActivatedChanged(bool bActivated)
{
	struct FParams { bool Activated; } P{ bActivated };
	for (FScriptDelegate& D : OnGraphicsSettingsActivatedChanged)
	{
		if (D.IsBound()) D.ProcessDelegate<UObject>(&P);
	}
}

// ---- BP functions ----

void UUMG_SettingBase_C::InitializeSwitcher()
{
	// empty in the BP
}

void UUMG_SettingBase_C::RestoreFocus()
{
	// BP: switch MainSwitcher->GetActiveWidgetIndex(): 0 MouseKeyboard / 1 Graphics / 2 AudioLanguage
	if (!MainSwitcher) return; // port guard: BP assumes the widget tree exists
	const int32 Idx = MainSwitcher->GetActiveWidgetIndex();
	switch (Idx)
	{
	case 0: if (UMG_SettingMouseKeyboard) UMG_SettingMouseKeyboard->InitializeFocus(); break;
	case 1: if (UMG_SettingGraphics) UMG_SettingGraphics->InitializeFocus(); break;
	case 2: if (UMG_SettingAudioLanguage) UMG_SettingAudioLanguage->InitializeFocus(); break;
	default: break;
	}
}

void UUMG_SettingBase_C::CallNotifyShowReset() { TryReset(); }
void UUMG_SettingBase_C::CallNotifyTryBack()   { TryBack(); }
void UUMG_SettingBase_C::CallNotifyTrySave()   { TrySave(); }

void UUMG_SettingBase_C::K2_TryBack()             { ExecuteUbergraph_UMG_SettingBase(30); }
void UUMG_SettingBase_C::K2_ShowSaveConfirmPage() { ExecuteUbergraph_UMG_SettingBase(50); }
void UUMG_SettingBase_C::K2_ShowResetConfirmPage(){ ExecuteUbergraph_UMG_SettingBase(65); }

void UUMG_SettingBase_C::K2_SwitchPageTab(bool bToLeft)
{
	K2Node_Event_bToLeft = bToLeft;
	ExecuteUbergraph_UMG_SettingBase(80);
}

static FText PBPopUpTableText(const TCHAR* TableKey)
{
	// string table /Game/StringTable/Localization/Other/PopUp.PopUp
	return FText::FromStringTable(FName(TEXT("/Game/StringTable/Localization/Other/PopUp.PopUp")), TableKey);
}

void UUMG_SettingBase_C::ShowSaveConfirmPage()
{
	// BP: ConfirmOptionArray = [PopUp.Other_PopUp_Confirm.Title, PopUp.Other_PopUp_Cancel.Title]
	TArray<FText> ConfirmOptionArray;
	ConfirmOptionArray.Add(PBPopUpTableText(TEXT("Other_PopUp_Confirm.Title")));
	ConfirmOptionArray.Add(PBPopUpTableText(TEXT("Other_PopUp_Cancel.Title")));

	ULocalPlayerSubsystem* Sub = USubsystemBlueprintLibrary::GetLocalPlayerSubsystem(this, UPBPromptManager::StaticClass());
	if (Sub)
	{
		UPBPromptManager* PM = Cast<UPBPromptManager>(Sub);
		FScriptDelegate Delegate;
		Delegate.BindUFunction(this, FName(TEXT("HandleConfirmSaveOption")));
		PM->PopUp(
			PBPopUpTableText(TEXT("Other_PopUp_ApplySave.Title")),
			PBPopUpTableText(TEXT("Other_PopUp_ConfirmOperation.Title")),
			ConfirmOptionArray,
			Delegate);
	}
}

void UUMG_SettingBase_C::ShowResetConfirmPage()
{
	// BP: ConfirmOptionArray = [localized "CONFIRM", localized "CANCEL"]
	TArray<FText> ConfirmOptionArray;
	ConfirmOptionArray.Add(NSLOCTEXT("PBRecomp", "SettingResetConfirm", "CONFIRM"));
	ConfirmOptionArray.Add(NSLOCTEXT("PBRecomp", "SettingResetCancel", "CANCEL"));

	FScriptDelegate Delegate;
	Delegate.BindUFunction(this, FName(TEXT("HandleResetConfirm")));

	ULocalPlayerSubsystem* Sub = USubsystemBlueprintLibrary::GetLocalPlayerSubsystem(this, UPBPromptManager::StaticClass());
	if (Sub)
	{
		UPBPromptManager* PM = Cast<UPBPromptManager>(Sub);
		PM->PopUp(
			PBPopUpTableText(TEXT("Other_PopUp_Reset.Title")),
			PBPopUpTableText(TEXT("Other_PopUp_ConfirmOperation.Title")),
			ConfirmOptionArray,
			Delegate);
	}
}

void UUMG_SettingBase_C::HandleResetConfirm(int32 Index_0)
{
	// BP: Index == 0 -> ResetOption()
	if (Index_0 == 0) ResetOption();
}

void UUMG_SettingBase_C::ResetOption()
{
	// BP: IsValid(MainSwitcher) -> GetActiveWidget -> Cast SettingPageBase -> Reset()
	if (!MainSwitcher) return;
	UWidget* Active = MainSwitcher->GetActiveWidget();
	if (!Active) return;
	UUMG_SettingPageBase_C* Page = Cast<UUMG_SettingPageBase_C>(Active);
	if (Page) Page->Reset();
}

void UUMG_SettingBase_C::BindSubPageBtnClick()
{
	// BP: for each page in [MouseKeyboard, Graphics, AudioLanguage]:
	//     page->OnSwitchOptionListEvent += bind(this, HandleLeaveOptionList)
	FScriptDelegate Delegate;
	Delegate.BindUFunction(this, FName(TEXT("HandleLeaveOptionList")));
	UUMG_SettingPageBase_C* Pages[] = { UMG_SettingMouseKeyboard, UMG_SettingGraphics, UMG_SettingAudioLanguage };
	for (UUMG_SettingPageBase_C* Page : Pages)
	{
		if (Page) Page->OnSwitchOptionListEvent.Add(Delegate);
	}
}

void UUMG_SettingBase_C::BackPreviousEvent(bool bQuitgame)
{
	// BP: HandleLeaveOptionList() (bQuitgame unused)
	HandleLeaveOptionList();
}

void UUMG_SettingBase_C::OnShowButtonSetting(bool bShow)
{
	BroadcastOnShowControllerButtonSettingEvent(bShow);
}

void UUMG_SettingBase_C::IsContainsKey(FName InputActionName, const FKey& InKey, bool& bContains)
{
	// BP: PBOptions engine subsystem -> GetCurrentActivateInputDevice(false) -> GetKeysOfInput -> Array_Contains
	bContains = false;
	UPBOptions* Opt = (UPBOptions*)GEngine->GetEngineSubsystemBase(UPBOptions::StaticClass());
	if (!Opt) return;
	const EInputDevice Device = Opt->GetCurrentActivateInputDevice(false);
	const TArray<FKey> Keys = Opt->GetKeysOfInput(InputActionName, 0.0f, false, Device);
	bContains = Keys.Contains(InKey);
}

void UUMG_SettingBase_C::OnMainSwitcherPBOnWidgetSwich(int32 CurrentSelectIndex, int32 LastSelectIndex)
{
	K2Node_ComponentBoundEvent_CurrentSelectIndex = CurrentSelectIndex;
	K2Node_ComponentBoundEvent_LastSelectIndex = LastSelectIndex;
	ExecuteUbergraph_UMG_SettingBase(162);
}

void UUMG_SettingBase_C::OnGraphicsActivationChanged_1() { ExecuteUbergraph_UMG_SettingBase(517); }
void UUMG_SettingBase_C::OnGraphicsActivationChanged_2() { ExecuteUbergraph_UMG_SettingBase(538); }

void UUMG_SettingBase_C::ExecuteUbergraph_UMG_SettingBase(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 15: // OnInitialized
		BindSubPageBtnClick();
		break;

	case 30: // K2_TryBack
		BroadcastOnTryBackEvent();
		break;

	case 50: // K2_ShowSaveConfirmPage
		ShowSaveConfirmPage();
		break;

	case 65: // K2_ShowResetConfirmPage
		ShowResetConfirmPage();
		break;

	case 80: // K2_SwitchPageTab
		if (!MainSwitcher) break;
		if (K2Node_Event_bToLeft) MainSwitcher->ActivatePreviousWidget(false);
		else MainSwitcher->ActivateNextWidget(false);
		break;

	case 162: // MainSwitcher PBOnWidgetSwich
	{
		HandleLeaveOptionList();
		if (MainSwitcher)
		{
			UWidget* Active = MainSwitcher->GetActiveWidget();
			UUMG_SettingPageBase_C* Page = Cast<UUMG_SettingPageBase_C>(Active);
			if (Page) Page->InitializeFocus();
			if (K2Node_ComponentBoundEvent_CurrentSelectIndex != K2Node_ComponentBoundEvent_LastSelectIndex)
			{
				const FString NameSelf = UKismetSystemLibrary::GetDisplayName(this);
				const FString NameActive = UKismetSystemLibrary::GetDisplayName(Active);
				UPBSystemLibrary::SetGameData(this, NameSelf, NameActive);
			}
		}
		break;
	}

	case 517:
		BroadcastOnGraphicsSettingsActivatedChanged(true);
		break;

	case 538:
		BroadcastOnGraphicsSettingsActivatedChanged(false);
		break;

	default:
		break;
	}
}
