// E-stage port of BP class UMG_CommonSetting_C (from K2 rewrite / SDK type map).
// (main-menu settings page; sibling of UMG_CommonSetting_InRange_C)
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompUMGCommonSetting.generated.h"

class UUMG_SettingBase_C;

UCLASS()
class UUMG_CommonSetting_C : public UPBCommonSettingWidget
{
	GENERATED_BODY()

public:
	// BP sub-widgets (null until wired)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_SettingBase_C* UMG_SettingBase = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_SettingBase_C* UMG_SettingBase_3 = nullptr;

	// BP members
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsMainMenu = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bShow = false;

	// persistent frame vars
	bool K2Node_Event_IsDesignTime = false;
	FFocusEvent K2Node_Event_InFocusEvent;

	virtual void NativeConstruct() override;
	virtual void NativePreConstruct() override;
	virtual void NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent) override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	// bound by name (BindUFunction) - must be UFUNCTION
	UFUNCTION(BlueprintCallable, Category="PBRecomp")
	void OnShowControllerButtonSetting(bool bShowSetting);

	UFUNCTION(BlueprintCallable, Category="PBRecomp")
	void BackToPreviousPage();

	UFUNCTION(BlueprintCallable, Category="PBRecomp")
	void ReturnPrevious();

	UFUNCTION(BlueprintCallable, Category="PBRecomp")
	void ReturnToPreviousEvent();

	void ExecuteUbergraph_UMG_CommonSetting(int32 EntryPoint);
	void K2_HandleSave();
	void K2_HandleResetThisPage();
	void K2_HandleExit();
	void K2_RestoreFocus();
	void BP_OnActivated();
	void IsMainMenu();
	void InitButtonTips();
	void ShowWidget();
	void RestoreFocus();
};
