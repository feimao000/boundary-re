// F deep-water port of BP class UI_MenuTitle_Small_C (K2 bytecode restored).
// Ubergraph entry map (PC -> semantics):
//   1478 Construct -> jump 15 -> FlashOn(true)
//   1273 PreConstruct -> jump 592 (full refresh)
//   1241 SetTitle; 492 SetInfo; 1278 SetKeyTipBox; 1163 SetCountBox;
//   1368 FlashOn; 1348 KeyTipButton click -> KeyTipButtonDispatcher.Broadcast()
//   31 title text; 114 count box; 653 key tip; 971 bottom line material + title color; 592 min width
#include "PBRecompUIMenuTitleSmall.h"

#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Components/Button.h"
#include "Components/SizeBox.h"
#include "Components/Widget.h"
#include "Animation/WidgetAnimation.h"
#include "Kismet/KismetTextLibrary.h"
#include "Materials/MaterialInstanceDynamic.h"

void UUI_MenuTitle_Small_C::NativeConstruct()
{
	Super::NativeConstruct();
	if (KeyTipButton)
	{
		KeyTipButton->OnClicked.AddDynamic(this, &UUI_MenuTitle_Small_C::OnKeyTipButtonClicked);
	}
	// BP Construct -> ExecuteUbergraph_UI_MenuTitle_Small(1478) -> jump 15 -> FlashOn(true)
	ExecuteUbergraph_UI_MenuTitle_Small(1478);
}

void UUI_MenuTitle_Small_C::NativePreConstruct()
{
	Super::NativePreConstruct();
	// BP: K2Node_Event_IsDesignTime = IsDesignTime; ExecuteUbergraph(1273) -> jump 592
	ExecuteUbergraph_UI_MenuTitle_Small(1273);
}

void UUI_MenuTitle_Small_C::OnKeyTipButtonClicked()
{
	// BP BndEvt__KeyTipButton_...OnButtonClickedEvent -> ExecuteUbergraph(1348)
	ExecuteUbergraph_UI_MenuTitle_Small(1348);
}

// ---- BP functions ----

void UUI_MenuTitle_Small_C::SetTitle(const FText& InTitle)
{
	// BP: K2Node_CustomEvent_Title = Title; ExecuteUbergraph(1241) -> let Title_Text := ...; jump 31
	Title_Text = InTitle;
	ExecuteUbergraph_UI_MenuTitle_Small(1241);
}

void UUI_MenuTitle_Small_C::SetInfo(const FText& InText, bool bIsHaveCountBox, int32 Numer, int32 Denomin)
{
	// BP: 492: assign InText / IsHaveCountBox / Numer / Denomin -> jump 592
	Title_Text = InText;
	IsHaveCountBox = bIsHaveCountBox;
	CurrentNum = Numer;
	MaxNum = Denomin;
	ExecuteUbergraph_UI_MenuTitle_Small(492);
}

void UUI_MenuTitle_Small_C::SetKeyTipBox(bool bIsHaveKeyTipBox, const FText& InKeyTipText, UTexture2D* InKeyTipIconTexture)
{
	// BP: 1278: assign bIsHaveKeyTipBox / KeyTipText / KeyTipIconTexture -> jump 653
	IsHaveKeyTipBox = bIsHaveKeyTipBox;
	KeyTipText = InKeyTipText;
	KeyTipIconTexture = InKeyTipIconTexture;
	ExecuteUbergraph_UI_MenuTitle_Small(1278);
}

void UUI_MenuTitle_Small_C::SetCountBox(bool bIsHaveCountBox, int32 InCurrentNum, int32 InMaxNum)
{
	// BP: 1163: assign bIsHaveCountBox / CurrentNum / MaxNum -> jump 114
	IsHaveCountBox = bIsHaveCountBox;
	CurrentNum = InCurrentNum;
	MaxNum = InMaxNum;
	ExecuteUbergraph_UI_MenuTitle_Small(1163);
}

void UUI_MenuTitle_Small_C::FlashOn(bool On)
{
	// BP: K2Node_CustomEvent_On = On; ExecuteUbergraph(1368)
	K2Node_CustomEvent_On = On;
	ExecuteUbergraph_UI_MenuTitle_Small(1368);
}

void UUI_MenuTitle_Small_C::ShowInPanel()
{
	SetVisibility(ESlateVisibility::Visible); // SetVisibility(0)
}

void UUI_MenuTitle_Small_C::ShowOutPanel()
{
	SetVisibility(ESlateVisibility::Hidden); // SetVisibility(2)
}

// ---- ubergraph bodies ----

void UUI_MenuTitle_Small_C::RefreshTitle()
{
	// L_31: CallFunc_TextToUpper_ReturnValue = TextToUpper(Title_Text); Title->SetText(...)
	const FText Upper = UKismetTextLibrary::TextToUpper(Title_Text);
	if (Title) Title->SetText(Upper);
}

void UUI_MenuTitle_Small_C::RefreshCountBox()
{
	// L_114
	if (CoundBox) CoundBox->SetVisibility(IsHaveCountBox ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	if (Count1)
	{
		Count1->SetText(UKismetTextLibrary::Conv_IntToText(CurrentNum, false, true, 1, 324));
		Count1->SetColorAndOpacity(CountTextColor);
	}
	if (Count2)
	{
		Count2->SetText(UKismetTextLibrary::Conv_IntToText(MaxNum, false, true, 1, 324));
	}
}

void UUI_MenuTitle_Small_C::RefreshKeyTip()
{
	// L_653
	if (KeyTipBox) KeyTipBox->SetVisibility(IsHaveKeyTipBox ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	if (KeyTip)
	{
		KeyTip->SetText(UKismetTextLibrary::TextToUpper(KeyTipText));
		KeyTip->SetColorAndOpacity(KeyTipTextColor);
	}
	if (KeyTipIcon) KeyTipIcon->SetBrushFromTexture(KeyTipIconTexture, false);
}

void UUI_MenuTitle_Small_C::RefreshBottomLine()
{
	// L_971
	if (BottomLine)
	{
		UMaterialInstanceDynamic* Dyn = BottomLine->GetDynamicMaterial();
		if (Dyn)
		{
			Dyn->SetVectorParameterValue(FName(TEXT("Color1")), BottomLine_Color_L);
			Dyn->SetVectorParameterValue(FName(TEXT("Color2")), BottomLine_Color_R);
		}
	}
	if (Title) Title->SetColorAndOpacity(TitleTextColor);
}

void UUI_MenuTitle_Small_C::RefreshMinWidth()
{
	// L_592 head: SizeBox_102->SetMinDesiredWidth(MinWidth)
	if (SizeBox_102) SizeBox_102->SetMinDesiredWidth(MinWidth);
}

void UUI_MenuTitle_Small_C::ExecuteUbergraph_UI_MenuTitle_Small(int32 EntryPoint)
{
	// BP ubergraph: PushExecutionFlow(1483); ComputedJump(EntryPoint).
	// The L_592 push chain (push 971, push 653, push 114, goto 31) pops in order
	// 31 -> 114 -> 653 -> 971, i.e. title, count, keytip, bottom line.
	switch (EntryPoint)
	{
	case 15:   // FlashOn(true) continuation from Construct
	case 1478: // Construct
		FlashOn(true);
		break;
	case 31:
	case 1241:
		RefreshTitle();
		break;
	case 114:
	case 1163:
		RefreshCountBox();
		break;
	case 653:
	case 1278:
		RefreshKeyTip();
		break;
	case 971:
		RefreshBottomLine();
		break;
	case 492:
	case 592:
	case 1273:
		RefreshMinWidth();
		RefreshTitle();
		RefreshCountBox();
		RefreshKeyTip();
		RefreshBottomLine();
		break;
	case 1348:
		KeyTipButtonDispatcher.Broadcast();
		break;
	case 1368:
		if (K2Node_CustomEvent_On)
		{
			if (Flash) PlayAnimation(Flash, 0.0f, 0, EUMGSequencePlayMode::Forward, 1.0f, false);
		}
		else
		{
			if (Flash) PlayAnimation(Flash, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, true);
		}
		break;
	default:
		break;
	}
}

