// E-stage port of BP class Card_ConfirmPage_C (from K2 rewrite / SDK type map).
// Replaces the empty stub in PBRecompStubs.h (removed there).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompCardConfirmPage.generated.h"

class UWidgetAnimation;
class UButton;
class UConfirmPageButton_C;
class USizeBox;
class UImage;
class UVerticalBox;
class UTextBlock;
class UUI_MenuTitle_Small_C;

UCLASS()
class UCard_ConfirmPage_C : public UPBCommonActivatableWidget
{
	GENERATED_BODY()

public:
	// BP sub-widgets/animations (null until wired)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Focus_False = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Focus_True = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UButton* BackgroundButton = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UConfirmPageButton_C* ConfirmPageButton_No = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UConfirmPageButton_C* ConfirmPageButton_Yes = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USizeBox* FALSE_0 = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* Image_112 = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UVerticalBox* SwitchButtonBox = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* Text_Discription = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUI_MenuTitle_Small_C* TitleBoard_Sub = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USizeBox* TRUE_0 = nullptr;

	// BP members
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool OnlyYes = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool BackgroundToNo = false;

	// BP multicast Ret(bool) - approximated as TArray<FScriptDelegate>
	TArray<FScriptDelegate> Ret_bool_;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool FocusToYes = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool LastFocusToYes = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor TrueBotton_NormalColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor TrueBotton_FocusColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor FalseBotton_NormalColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor FalseBotton_FocusColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bShouldHandleFocus = false;

	// BP multicast JustClose - approximated as TArray<FScriptDelegate>
	TArray<FScriptDelegate> JustClose;

	// persistent frame vars
	bool HasMadeDesicision = false;
	bool K2Node_CustomEvent_OnlyYes = false;
	bool K2Node_ComponentBoundEvent_NewFocused = false;
	bool K2Node_ComponentBoundEvent_NewFocused_2 = false;
	FFocusEvent K2Node_Event_InFocusEvent;

	// dispatcher broadcast helpers for the TArray<FScriptDelegate> approximations
	void BroadcastRetBool(bool bYES);
	void BroadcastJustClose();

	// BP events -> native hooks / UFUNCTION handlers
	virtual void NativeConstruct() override;
	virtual void NativePreConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual void NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent) override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
	virtual FReply NativeOnKeyUp(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	UFUNCTION(BlueprintCallable, Category="PBRecomp")
	void OnYesClicked();

	UFUNCTION(BlueprintCallable, Category="PBRecomp")
	void OnYesFocusChanged(bool NewFocused);

	UFUNCTION(BlueprintCallable, Category="PBRecomp")
	void OnNoClicked();

	UFUNCTION(BlueprintCallable, Category="PBRecomp")
	void OnNoFocusChanged(bool NewFocused);

	UFUNCTION(BlueprintCallable, Category="PBRecomp")
	void OnBackgroundClicked();

	void ExecuteUbergraph_Card_ConfirmPage(int32 EntryPoint);
	void ShowIn();
	void ShowOut();
	void SetCustomFocus();
	void Designer_OnlyYes(bool OnlyYes_0);
	void Designer_Focus();
	void Set_Info(const FText& MainTitle, const FText& Description, const FText& YesText, const FText& NoText, bool OnlyYesButton, bool BackgroundToNo_0, bool ShouldHandleFocus, const FScriptDelegate& Event_bool_Yes_);
	void Confirm(bool bYes);
	FEventReply GamepadBackKey();
	FEventReply OnKeyDown_0(const FGeometry& MyGeometry, const FKeyEvent& InKeyEvent);
	FEventReply OnKeyUp_0(const FGeometry& MyGeometry, const FKeyEvent& InKeyEvent);
};
