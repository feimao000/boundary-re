// E-stage port of BP class UMG_CommonSetting_InRange_C (from K2 rewrite / SDK type map).
#include "PBRecompUMGCommonSettingInRange.h"
#include "PBRecompStubs.h"
#include "PBRecompFLPlaySoundFunction.h"
#include "PBRecompUMGSettingPageBase.h"
#include "PBRecompUMGSettingBase.h"

#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "GameFramework/PlayerController.h"
#include "Subsystems/SubsystemBlueprintLibrary.h"

void UUMG_CommonSetting_InRange_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_UMG_CommonSetting_InRange(195)
	ExecuteUbergraph_UMG_CommonSetting_InRange(195);
}

void UUMG_CommonSetting_InRange_C::NativePreConstruct()
{
	Super::NativePreConstruct();
	K2Node_Event_IsDesignTime = IsDesignTime();
	ExecuteUbergraph_UMG_CommonSetting_InRange(10);
}

void UUMG_CommonSetting_InRange_C::ExecuteUbergraph_UMG_CommonSetting_InRange(int32 EntryPoint)
{
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;

	switch (EntryPoint)
	{
	case 10:  goto L_10;   // PreConstruct branch (empty)
	case 195: goto L_397;  // Construct branch (empty)
	case 200: goto L_397;  // K2_RestoreFocus override branch (empty)
	case 205: goto L_15;   // BP_OnActivated: show + init switcher + set game data
	case 210: goto L_210;  // K2_RestoreFocus: UMG_SettingBase_3->RestoreFocus()
	case 251: goto L_251;  // K2_HandleExit: CheckNeedToSave(ReturnPrevious)
	case 320: goto L_320;  // K2_HandleResetThisPage
	case 361: goto L_361;  // K2_HandleSave
	default: return;
	}

L_10:
	goto L_397;

L_15:
	if (UMG_SettingBase) UMG_SettingBase->SetVisibility(ESlateVisibility::Collapsed); // SetVisibility(1)
	if (UMG_SettingBase_3) UMG_SettingBase_3->InitializeSwitcher();
	RestoreFocus();
	{
		FString Name1 = UKismetSystemLibrary::GetDisplayName(this);
		FString Name2 = UKismetSystemLibrary::GetDisplayName(this);
		UPBSystemLibrary::SetGameData(this, Name2, Name1);
	}
	goto L_397;

L_210:
	if (UMG_SettingBase_3) UMG_SettingBase_3->RestoreFocus();
	goto L_397;

L_251:
	K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("ReturnPrevious")));
	if (UMG_SettingBase_3) UMG_SettingBase_3->CheckNeedToSave(K2Node_CreateDelegate_OutputDelegate);
	goto L_397;

L_320:
	if (UMG_SettingBase_3) UMG_SettingBase_3->CallNotifyShowReset();
	goto L_397;

L_361:
	if (UMG_SettingBase_3) UMG_SettingBase_3->CallNotifyTrySave();
	goto L_397;

L_397:
	return;
}

void UUMG_CommonSetting_InRange_C::K2_HandleSave()          { ExecuteUbergraph_UMG_CommonSetting_InRange(361); }
void UUMG_CommonSetting_InRange_C::K2_HandleResetThisPage() { ExecuteUbergraph_UMG_CommonSetting_InRange(320); }
void UUMG_CommonSetting_InRange_C::K2_HandleExit()          { ExecuteUbergraph_UMG_CommonSetting_InRange(251); }
void UUMG_CommonSetting_InRange_C::K2_RestoreFocus()        { ExecuteUbergraph_UMG_CommonSetting_InRange(210); }
void UUMG_CommonSetting_InRange_C::BP_OnActivated()         { ExecuteUbergraph_UMG_CommonSetting_InRange(205); }

void UUMG_CommonSetting_InRange_C::OnShowControllerButtonSetting(bool bShowSetting)
{
	// BP: bShow ? SetVisibility(1) : SetVisibility(0)  (SDK ESlateVisibility: 1=Collapsed, 0=Visible)
	SetVisibility(bShowSetting ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
}

void UUMG_CommonSetting_InRange_C::IsMainMenu()
{
	AGameModeBase* GM = UGameplayStatics::GetGameMode(this);
	APBGameMode_Menu* AsMenu = Cast<APBGameMode_Menu>(GM);
	bIsMainMenu = (AsMenu != nullptr);
}

void UUMG_CommonSetting_InRange_C::InitButtonTips()
{
	// empty in the BP
}

void UUMG_CommonSetting_InRange_C::BackToPreviousPage()
{
	// empty in the BP
}

void UUMG_CommonSetting_InRange_C::ShowWidget()
{
	SetVisibility(ESlateVisibility::Visible); // SetVisibility(0)
	if (UMG_SettingBase_3) UMG_SettingBase_3->SetFocus();
}

void UUMG_CommonSetting_InRange_C::RestoreFocus()
{
	UWidget* Active = (UMG_SettingBase && UMG_SettingBase->MainSwitcher) ? UMG_SettingBase->MainSwitcher->GetActiveWidget() : nullptr;
	if (IsValid(Active))
	{
		UUMG_SettingPageBase_C* Page = Cast<UUMG_SettingPageBase_C>(Active);
		if (Page && IsValid(Page->FocusOptionWidget))
		{
			Page->FocusOptionWidget->SetFocus();
		}
	}
}

void UUMG_CommonSetting_InRange_C::ReturnPrevious()
{
	// BP: GetLocalPlayerSubsystem(this, PBMainMenuManager)->InGameReturnPrevious(this)
	if (UPBMainMenuManager* Mgr = Cast<UPBMainMenuManager>(USubsystemBlueprintLibrary::GetLocalPlayerSubsystem(this, UPBMainMenuManager::StaticClass())))
	{
		Mgr->InGameReturnPrevious(this);
	}
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (PC)
	{
		UWidgetBlueprintLibrary::SetInputMode_GameOnly(PC);
		PC->bShowMouseCursor = false;
	}
}

void UUMG_CommonSetting_InRange_C::BP_OnHandleBackAction()
{
	// empty in the BP (returns without a value)
}

UWidget* UUMG_CommonSetting_InRange_C::BP_GetDesiredFocusTarget()
{
	return UMG_SettingBase;
}



