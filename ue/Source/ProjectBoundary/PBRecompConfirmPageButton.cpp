// E-stage port of BP class ConfirmPageButton_C (from K2 rewrite / SDK type map).
#include "PBRecompConfirmPageButton.h"

#include "Components/Overlay.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/Spacer.h"
#include "Components/Button.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "PBRecompStubs.h"
#include "PBRecompFLPlaySoundFunction.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBRecompCPButton, Log, All);

static void PBSoundUI(UObject* WorldContext, const TCHAR* EventID)
{
	// FL_PlaySoundFunction_C::TriggerEventUISound is still a stub - plays nothing.
	UFL_PlaySoundFunction_C::TriggerEventUISound(FName(EventID), WorldContext);
}

void UConfirmPageButton_C::NativePreConstruct()
{
	Super::NativePreConstruct();
	// BP PreConstruct -> ExecuteUbergraph_ConfirmPageButton(909)
	ExecuteUbergraph_ConfirmPageButton(909);
}

void UConfirmPageButton_C::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	K2Node_Event_MyGeometry = MyGeometry;
	K2Node_Event_InDeltaTime = InDeltaTime;
	ExecuteUbergraph_ConfirmPageButton(484);
}

void UConfirmPageButton_C::SetBottonText(const FText& BottonText_0)
{
	K2Node_CustomEvent_BottonText = BottonText_0;
	ExecuteUbergraph_ConfirmPageButton(2619);
}

void UConfirmPageButton_C::SetText(const FText& BottonText_2)
{
	K2Node_CustomEvent_BottonText_2 = BottonText_2;
	ExecuteUbergraph_ConfirmPageButton(2295);
}

void UConfirmPageButton_C::SetColor(const FLinearColor& NormalColor_0, const FLinearColor& HoveredColor_0, const FLinearColor& PressedColor_0)
{
	K2Node_CustomEvent_NormalColor = NormalColor_0;
	K2Node_CustomEvent_HoveredColor = HoveredColor_0;
	K2Node_CustomEvent_PressedColor = PressedColor_0;
	ExecuteUbergraph_ConfirmPageButton(2209);
}

void UConfirmPageButton_C::Designer_OnFocus()
{
	ExecuteUbergraph_ConfirmPageButton(94);
}

void UConfirmPageButton_C::Designer_OnUnfocus()
{
	ExecuteUbergraph_ConfirmPageButton(288);
}

void UConfirmPageButton_C::ExecuteUbergraph_ConfirmPageButton(int32 EntryPoint)
{
	TArray<int32> FlowStack;
	int32 FlowPC = EntryPoint;
	FlowStack.Push(2692);
	goto Dispatch;

Dispatch:
	switch (FlowPC)
	{
	case 94:   goto L_94;
	case 288:  goto L_288;
	case 484:  goto L_484;
	case 909:  goto L_909;
	case 2209: goto L_2209;
	case 2295: goto L_2295;
	case 2368: goto L_2368;
	case 2392: goto L_2392;
	case 2412: goto L_2412;
	case 2432: goto L_2432;
	case 2529: goto L_2529;
	case 2549: goto L_2549;
	case 2584: goto L_2584;
	case 2619: goto L_2619;
	case 966:  goto L_966;   // flow-stack target (Push 966 -> stmt 958)
	case 1716: goto L_1716;  // flow-stack target (Push 1716 -> stmt 1708)
	case 2167: goto L_2167;  // flow-stack target (Push 2167 -> stmt 2159)
	case 2692: goto L_2692;  // flow-stack target (Push 2692 -> return)
	default: return;
	}

L_15: // click cascade body
	OnRegistedButtonClicked.Broadcast(ButtonIndex);
	PBSoundUI(this, TEXT("UI_Click_General"));
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2692;

L_94: // Designer_OnFocus branch
	if (BackgroundImage) BackgroundImage->SetColorAndOpacity(HoveredColor);
	if (BracketsBox) BracketsBox->SetRenderOpacity(FocusOpacity);
	if (TextBox) TextBox->SetRenderOpacity(FocusOpacity);
	UE_LOG(LogPBRecompCPButton, Verbose, TEXT("Focus")); // BP PrintString "Focus"
	IsFocus = true;
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2692;

L_288: // Designer_OnUnfocus branch
	if (BackgroundImage) BackgroundImage->SetColorAndOpacity(NormalColor);
	if (BracketsBox) BracketsBox->SetRenderOpacity(NormalOpacity);
	if (TextBox) TextBox->SetRenderOpacity(NormalOpacity);
	UE_LOG(LogPBRecompCPButton, Verbose, TEXT("Unfocus")); // BP PrintString "Unfocus"
	IsFocus = false;
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2692;

L_484: // Tick: interpolate brackets divide size + shadow opacity toward focus state
	BracketsDivideSize = UKismetMathLibrary::FInterpTo(BracketsDivideSize, IsFocus ? BracketsFocusDivide : BracketsNormalDivide, K2Node_Event_InDeltaTime, 6.0f);
	if (BracketsDivide) BracketsDivide->SetSize(FVector2D(BracketsDivideSize, 0.0f));
	ActiveShadowOpacity = UKismetMathLibrary::FInterpTo(ActiveShadowOpacity, IsFocus ? FocusShadowOpacity : NormalShadowOpacity, K2Node_Event_InDeltaTime, 6.0f);
	if (BlackShadow) BlackShadow->SetRenderOpacity(ActiveShadowOpacity);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2692;

L_909: // PreConstruct: style cascade
	FlowStack.Push(2167);
	FlowStack.Push(1716);
	FlowStack.Push(966);
	if (BackgroundImage) BackgroundImage->SetColorAndOpacity(NormalColor);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2692;

L_966: // brackets styling (flow target of Push(966))
	if (BracketsBox) BracketsBox->SetVisibility(UseBrackets ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	if (BracketsDivide) BracketsDivide->SetSize(FVector2D(BracketsNormalDivide, 0.0f));
	{
		// BP: rebuild a SlateFontInfo from brackets_L's font with BracketsTypeFace/BracketsSize
		// BP read brackets_L->Font (compiled sub-widget); C++ port has no widget tree -> base on FontFamily
		FSlateFontInfo K2Node_MakeStruct_SlateFontInfo = FontFamily;
		K2Node_MakeStruct_SlateFontInfo.TypefaceFontName = BracketsTypeFace;
		K2Node_MakeStruct_SlateFontInfo.Size = BracketsSize;
		K2Node_MakeStruct_SlateFontInfo.LetterSpacing = 0;
		if (brackets_L) brackets_L->SetFont(K2Node_MakeStruct_SlateFontInfo);
		if (brackets_R) brackets_R->SetFont(K2Node_MakeStruct_SlateFontInfo);
		if (brackets_L) brackets_L->SetColorAndOpacity(FSlateColor(BracketsColor));
		if (brackets_R) brackets_R->SetColorAndOpacity(FSlateColor(BracketsColor));
	}
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2692;

L_1716: // text styling (flow target of Push(1716))
	{
		FSlateColor K2Node_MakeStruct_SlateColor_2(TextColor); // BP: SpecifiedColor = TextColor
		if (Botton) Botton->SetColorAndOpacity(K2Node_MakeStruct_SlateColor_2);
		FSlateFontInfo K2Node_MakeStruct_SlateFontInfo_2 = FontFamily;
		// BP: FontMaterial/OutlineSettings copied from Botton->Font; kept default (no getter in UE4.27 UTextBlock)
		K2Node_MakeStruct_SlateFontInfo_2.TypefaceFontName = TextTypeFace;
		K2Node_MakeStruct_SlateFontInfo_2.Size = TextSize;
		K2Node_MakeStruct_SlateFontInfo_2.LetterSpacing = 0;
		if (Botton) Botton->SetFont(K2Node_MakeStruct_SlateFontInfo_2);
		if (Botton) Botton->SetText(Text);
	}
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2692;

L_2167: // shadow (flow target of Push(2167))
	if (BlackShadow) BlackShadow->SetRenderOpacity(NormalShadowOpacity);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2692;

L_2209: // SetColor body: store colors, then run the style cascade
	NormalColor = K2Node_CustomEvent_NormalColor;
	HoveredColor = K2Node_CustomEvent_HoveredColor;
	PressedColor = K2Node_CustomEvent_PressedColor;
	goto L_924;

L_924: // SetColor's re-entry into the cascade (label inside the PreConstruct region)
	FlowStack.Push(2167);
	FlowStack.Push(1716);
	FlowStack.Push(966);
	if (BackgroundImage) BackgroundImage->SetColorAndOpacity(NormalColor);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2692;

L_2295: // SetText body
	Text = K2Node_CustomEvent_BottonText_2;
	if (Botton) Botton->SetText(Text);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2692;

L_2368: // SubButton clicked
	OnButtonClicked.Broadcast();
	goto L_15;

L_2392: // pressed
	OnButtonPressed.Broadcast();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2692;

L_2412: // released
	OnButtonReleaseed.Broadcast();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2692;

L_2432: // hovered
	OnButtonHovered.Broadcast();
	if (!AutoHovernToFocus) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2692; }
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
		if (SubButton && PC) SubButton->SetUserFocus(PC);
	}
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2692;

L_2529: // unhovered
	OnButtonUnhovered.Broadcast();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2692;

L_2549: // added to focus path
	FocusChanged.Broadcast(true);
	Designer_OnFocus();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2692;

L_2584: // removed from focus path
	FocusChanged.Broadcast(false);
	Designer_OnUnfocus();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2692;

L_2619: // SetBottonText body
	BottonText = K2Node_CustomEvent_BottonText;
	if (Botton) Botton->SetText(BottonText);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2692;

L_2692:
	return;
}

