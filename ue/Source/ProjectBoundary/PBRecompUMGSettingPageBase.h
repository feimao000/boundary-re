// F deep-water port of BP class UMG_SettingPageBase_C (K2 bytecode restored; replaces PBRecompStubs stub).
// SDK: UUMG_SettingPageBase_C : UPBSettingPageBaseWidget.
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompUMGSettingPageBase.generated.h"

class UUserWidget;
class UPanelWidget;
class UWidgetSwitcher;
class UUMG_Option_C;

UCLASS()
class UUMG_SettingPageBase_C : public UPBSettingPageBaseWidget
{
	GENERATED_BODY()

public:
	// BP multicast (TArray<FScriptDelegate> approximation, same as SettingBase)
	TArray<FScriptDelegate> OnSwitchOptionListEvent;

	void BroadcastOnSwitchOptionListEvent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUserWidget* FocusOptionWidget = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 SubPageIndex = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPanelWidget* SubPagePanel = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetSwitcher* OptionListSwitcher = nullptr;

	// ---- BP functions ----
	// BP_OnActivated overrides the UCommonActivatableWidget UFUNCTION - no UFUNCTION() here.
	void BP_OnActivated();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SwitchOptionList(int32 Index_0);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ResetOption(UUMG_Option_C* Option);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ResetOptionBySwitcher(UWidgetSwitcher* Switcher);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Reset(); // empty in the BP

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Set_Focus_Option_Widget(TArray<UWidget*>& WidgetArray);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void InitializeFocus();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void InitializeSubPageCard();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SelectedSubPageCard(int32 Index_0);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void InitializeFocusOption();

	virtual void NativeConstruct() override;

	void ExecuteUbergraph_UMG_SettingPageBase(int32 EntryPoint);

private:
	// persistent loop vars (BP frame locals kept as members, BP style)
	int32 Temp_int_Loop_Counter_Variable = 0;
	int32 Temp_int_Array_Index_Variable = 0;
	bool Temp_bool_True_if_break_was_hit_Variable = false;
};
