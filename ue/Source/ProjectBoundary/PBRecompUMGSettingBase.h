// F deep-water port of BP class UMG_SettingBase_C (K2 bytecode restored; replaces PBRecompStubs stub).
// SDK: UUMG_SettingBase_C : UPBSettingWidget.  Field types follow the Dumper-7 SDK dump.
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompUMGSettingBase.generated.h"

class UPBAdvancedSwitcher;
class UUMG_SettingPageBase_C;
class UPBUserWidget;

UCLASS()
class UUMG_SettingBase_C : public UPBSettingWidget
{
	GENERATED_BODY()

public:
	// ---- BP sub-widgets (null until wired) ----
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPBAdvancedSwitcher* MainSwitcher = nullptr;

	// E-stage approximation kept for existing callers; NOT in the SDK field list of UMG_SettingBase_C.
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPBAdvancedSwitcher* SettingSwitcher = nullptr;

	// SDK: UUMG_ContentFilter_C / UUMG_SettingController_C are separate widget BPs (not extracted);
	// the four pages below are declared with their common base UUMG_SettingPageBase_C.
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUserWidget* UMG_ContentFilter = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_SettingPageBase_C* UMG_SettingAudioLanguage = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_SettingPageBase_C* UMG_SettingController = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_SettingPageBase_C* UMG_SettingGraphics = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_SettingPageBase_C* UMG_SettingMouseKeyboard = nullptr;

	// ---- BP members (SDK types) ----
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 CurrentPageIndex = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPBUserWidget* FocusWidget = nullptr;

	// BP multicast delegates (TArray<FScriptDelegate> approximation, kept from E-stage)
	TArray<FScriptDelegate> OnShowControllerButtonSettingEvent;
	TArray<FScriptDelegate> OnTryBackEvent;
	TArray<FScriptDelegate> OnGraphicsSettingsActivatedChanged;

	// broadcast helpers for the FScriptDelegate approximations
	void BroadcastOnShowControllerButtonSettingEvent(bool bShow);
	void BroadcastOnTryBackEvent();
	void BroadcastOnGraphicsSettingsActivatedChanged(bool bActivated);

	// ---- BP functions ----
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void InitializeSwitcher(); // empty in the BP

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void RestoreFocus();

	// native UPBSettingWidget::CheckNeedToSave (SDK TDelegate<void()>; FScriptDelegate approximation)
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void CallNotifyShowReset();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void CallNotifyTryBack();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void CallNotifyTrySave();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void K2_TryBack();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void K2_ShowSaveConfirmPage();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void K2_ShowResetConfirmPage();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void K2_SwitchPageTab(bool bToLeft);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ShowSaveConfirmPage();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ShowResetConfirmPage();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void HandleResetConfirm(int32 Index_0);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ResetOption();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void BindSubPageBtnClick();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void BackPreviousEvent(bool bQuitgame);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void OnShowButtonSetting(bool bShow);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void IsContainsKey(FName InputActionName, const FKey& InKey, bool& bContains);

	// BP BndEvt__UMG_SettingBase_MainSwitcher_..._PBOnWidgetSwich
	UFUNCTION()
	void OnMainSwitcherPBOnWidgetSwich(int32 CurrentSelectIndex, int32 LastSelectIndex);

	// BP BndEvt__UMG_SettingBase_UMG_SettingGraphics_..._OnWidgetActivationChanged 1/2
	UFUNCTION()
	void OnGraphicsActivationChanged_1();
	UFUNCTION()
	void OnGraphicsActivationChanged_2();

	virtual void NativeOnInitialized() override;

	void ExecuteUbergraph_UMG_SettingBase(int32 EntryPoint);

private:
	// persistent frame vars (custom-event arguments stored BP style)
	int32 K2Node_ComponentBoundEvent_CurrentSelectIndex = 0;
	int32 K2Node_ComponentBoundEvent_LastSelectIndex = 0;
	bool K2Node_Event_bToLeft = false;
};
