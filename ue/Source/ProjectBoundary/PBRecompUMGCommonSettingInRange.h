// E-stage port of BP class UMG_CommonSetting_InRange_C (from K2 rewrite / SDK type map).
// Replaces the empty stub in PBRecompStubs.h (removed there).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompUMGCommonSettingInRange.generated.h"

class UUMG_SettingBase_C;

UCLASS()
class UUMG_CommonSetting_InRange_C : public UPBCommonSettingWidget
{
	GENERATED_BODY()

public:
	// BP sub-widgets (compiled inside the widget BP; null until wired)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_SettingBase_C* UMG_SettingBase = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_SettingBase_C* UMG_SettingBase_3 = nullptr;

	// BP members
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsMainMenu = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bShow = false;

	// persistent frame var
	bool K2Node_Event_IsDesignTime = false;

	virtual void NativeConstruct() override;
	virtual void NativePreConstruct() override;

	void ExecuteUbergraph_UMG_CommonSetting_InRange(int32 EntryPoint);
	void K2_HandleSave();
	void K2_HandleResetThisPage();
	void K2_HandleExit();
	void K2_RestoreFocus();
	void BP_OnActivated();
	void OnShowControllerButtonSetting(bool bShowSetting);
	void IsMainMenu();
	void InitButtonTips();
	void BackToPreviousPage();
	void ShowWidget();
	void RestoreFocus();
	void ReturnPrevious();
	void BP_OnHandleBackAction();
	UWidget* BP_GetDesiredFocusTarget();
};
