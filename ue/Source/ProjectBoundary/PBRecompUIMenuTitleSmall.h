// F deep-water port of BP class UI_MenuTitle_Small_C (K2 bytecode restored; replaces PBRecompStubs stub).
// SDK parent chain: UUI_MenuTitle_Small_C : UMainMenuWidget_Base_C : UPBMainMenuWidget : UPBUserWidget
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompUIMenuTitleSmall.generated.h"

class UTextBlock;
class UImage;
class UButton;
class USizeBox;
class UWidgetAnimation;
class UTexture2D;
class UHorizontalBox;
class UOverlay;
class UWidget;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPBRecompKeyTipButtonDispatcher);

UCLASS()
class UUI_MenuTitle_Small_C : public UPBMainMenuWidget
{
	GENERATED_BODY()

public:
	// ---- BP sub-widgets (compiled inside the widget BP; null until wired) ----
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UTextBlock* Title = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UTextBlock* Count1 = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UTextBlock* Count2 = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UHorizontalBox* CoundBox = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UOverlay* KeyTipBox = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UTextBlock* KeyTip = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UImage* KeyTipIcon = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UImage* BottomLine = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UButton* KeyTipButton = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class USizeBox* SizeBox_102 = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UWidgetAnimation* Flash = nullptr;

	// ---- BP members ----
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Title_Text;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsHaveCountBox = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 CurrentNum = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MaxNum = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MinWidth = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsHaveKeyTipBox = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText KeyTipText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UTexture2D* KeyTipIconTexture = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSlateColor TitleTextColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSlateColor KeyTipTextColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSlateColor CountTextColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor BottomLine_Color_L = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor BottomLine_Color_R = FLinearColor::White;

	UPROPERTY(BlueprintAssignable)
	FPBRecompKeyTipButtonDispatcher KeyTipButtonDispatcher;

	// persistent frame var (custom-event arguments stored on the widget, BP style)
	bool K2Node_CustomEvent_On = false;

	// ---- BP functions ----
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SetTitle(const FText& InTitle);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SetInfo(const FText& InText, bool bIsHaveCountBox, int32 Numer, int32 Denomin);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SetKeyTipBox(bool bIsHaveKeyTipBox, const FText& InKeyTipText, UTexture2D* InKeyTipIconTexture);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SetCountBox(bool bIsHaveCountBox, int32 InCurrentNum, int32 InMaxNum);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void FlashOn(bool On);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ShowInPanel();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ShowOutPanel();

	UFUNCTION()
	void OnKeyTipButtonClicked();

	virtual void NativeConstruct() override;
	virtual void NativePreConstruct() override;

	void ExecuteUbergraph_UI_MenuTitle_Small(int32 EntryPoint);

private:
	void RefreshTitle();
	void RefreshCountBox();
	void RefreshKeyTip();
	void RefreshBottomLine();
	void RefreshMinWidth();
};

