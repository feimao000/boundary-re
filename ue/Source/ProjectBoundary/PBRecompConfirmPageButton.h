// E-stage port of BP class ConfirmPageButton_C (from K2 rewrite / SDK type map).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompConfirmPageButton.generated.h"

class UOverlay;
class UImage;
class UTextBlock;
class USpacer;
class UButton;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPBRecompOnButtonClicked);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPBRecompOnButtonPressed);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPBRecompOnButtonReleaseed);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPBRecompOnButtonHovered);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPBRecompOnButtonUnhovered);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPBRecompFocusChanged, bool, NewFocused);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPBRecompOnRegistedButtonClicked, int32, ButtonIndex);

UCLASS()
class UConfirmPageButton_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	// BP sub-widgets (compiled inside the widget BP; null until wired to a widget tree)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UOverlay* BackgroundBoard = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* BackgroundImage = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* BlackShadow = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* Botton = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* brackets_L = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* brackets_R = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UOverlay* BracketsBox = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USpacer* BracketsDivide = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UButton* SubButton = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* TextBox = nullptr;

	// BP members
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor NormalColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor HoveredColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor PressedColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float FocusOpacity = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float NormalOpacity = 0.6f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float FocusShadowOpacity = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float NormalShadowOpacity = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ActiveShadowOpacity = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BracketsNormalDivide = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BracketsFocusDivide = 8.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BracketsDivideSize = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool UseBrackets = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool AutoHovernToFocus = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsFocus = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName BracketsTypeFace;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName TextTypeFace;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 BracketsSize = 24;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 TextSize = 18;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor BracketsColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor TextColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSlateFontInfo FontFamily;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Text;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText BottonText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ButtonIndex = 0;

	// BP custom-event dispatchers
	UPROPERTY(BlueprintAssignable)
	FPBRecompOnButtonClicked OnButtonClicked;

	UPROPERTY(BlueprintAssignable)
	FPBRecompOnButtonPressed OnButtonPressed;

	UPROPERTY(BlueprintAssignable)
	FPBRecompOnButtonReleaseed OnButtonReleaseed;

	UPROPERTY(BlueprintAssignable)
	FPBRecompOnButtonHovered OnButtonHovered;

	UPROPERTY(BlueprintAssignable)
	FPBRecompOnButtonUnhovered OnButtonUnhovered;

	UPROPERTY(BlueprintAssignable)
	FPBRecompFocusChanged FocusChanged;

	UPROPERTY(BlueprintAssignable)
	FPBRecompOnRegistedButtonClicked OnRegistedButtonClicked;

	// persistent frame vars
	FGeometry K2Node_Event_MyGeometry;
	float K2Node_Event_InDeltaTime = 0.0f;
	bool K2Node_Event_IsDesignTime = false;
	FText K2Node_CustomEvent_BottonText;
	FText K2Node_CustomEvent_BottonText_2;
	FLinearColor K2Node_CustomEvent_NormalColor;
	FLinearColor K2Node_CustomEvent_HoveredColor;
	FLinearColor K2Node_CustomEvent_PressedColor;

	virtual void NativePreConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	void ExecuteUbergraph_ConfirmPageButton(int32 EntryPoint);
	void SetBottonText(const FText& BottonText_0);
	void SetText(const FText& BottonText_2);
	void SetColor(const FLinearColor& NormalColor_0, const FLinearColor& HoveredColor_0, const FLinearColor& PressedColor_0);
	void Designer_OnFocus();
	void Designer_OnUnfocus();
};
