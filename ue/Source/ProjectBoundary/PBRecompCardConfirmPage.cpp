// E-stage port of BP class Card_ConfirmPage_C (from K2 rewrite / SDK type map).
#include "PBRecompCardConfirmPage.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/SizeBox.h"
#include "Animation/WidgetAnimation.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "PBRecompStubs.h"
#include "PBRecompFLPlaySoundFunction.h"
#include "PBRecompConfirmPageButton.h"
#include "PBRecompUIMenuTitleSmall.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBRecompCardConfirm, Log, All);

static void PBSoundUI_Card(UObject* WorldContext, const TCHAR* EventID)
{
	// FL_PlaySoundFunction_C::TriggerEventUISound is still a stub - plays nothing.
	UFL_PlaySoundFunction_C::TriggerEventUISound(FName(EventID), WorldContext);
}

void UCard_ConfirmPage_C::BroadcastRetBool(bool bYES)
{
	struct FParams { bool bYES; } P{ bYES };
	for (FScriptDelegate& D : Ret_bool_)
	{
		if (D.IsBound()) D.ProcessDelegate<UObject>(&P);
	}
}

void UCard_ConfirmPage_C::BroadcastJustClose()
{
	for (FScriptDelegate& D : JustClose)
	{
		if (D.IsBound()) D.ProcessDelegate<UObject>(nullptr);
	}
}

void UCard_ConfirmPage_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_Card_ConfirmPage(2492)
	ExecuteUbergraph_Card_ConfirmPage(2492);
}

void UCard_ConfirmPage_C::NativePreConstruct()
{
	Super::NativePreConstruct();
	// BP PreConstruct -> ExecuteUbergraph_Card_ConfirmPage(1245)
	ExecuteUbergraph_Card_ConfirmPage(1245);
}

void UCard_ConfirmPage_C::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	// BP Tick -> ExecuteUbergraph_Card_ConfirmPage(2522)
	ExecuteUbergraph_Card_ConfirmPage(2522);
}

void UCard_ConfirmPage_C::NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnRemovedFromFocusPath(InFocusEvent);
	K2Node_Event_InFocusEvent = InFocusEvent;
	ExecuteUbergraph_Card_ConfirmPage(2284);
}

FReply UCard_ConfirmPage_C::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	// BP OnKeyDown returns Handled() (the ubergraph branch is just ReturnValue = Handled())
	FEventReply R = OnKeyDown_0(InGeometry, InKeyEvent);
	return R.NativeReply;
}

FReply UCard_ConfirmPage_C::NativeOnKeyUp(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	FEventReply R = OnKeyUp_0(InGeometry, InKeyEvent);
	return R.NativeReply;
}

void UCard_ConfirmPage_C::OnYesClicked()          { ExecuteUbergraph_Card_ConfirmPage(2022); }
void UCard_ConfirmPage_C::OnYesFocusChanged(bool NewFocused) { K2Node_ComponentBoundEvent_NewFocused_2 = NewFocused; ExecuteUbergraph_Card_ConfirmPage(2088); }
void UCard_ConfirmPage_C::OnNoClicked()           { ExecuteUbergraph_Card_ConfirmPage(2153); }
void UCard_ConfirmPage_C::OnNoFocusChanged(bool NewFocused)  { K2Node_ComponentBoundEvent_NewFocused = NewFocused; ExecuteUbergraph_Card_ConfirmPage(2219); }
void UCard_ConfirmPage_C::OnBackgroundClicked()   { ExecuteUbergraph_Card_ConfirmPage(751); }

void UCard_ConfirmPage_C::ShowIn()        { ExecuteUbergraph_Card_ConfirmPage(15); }
void UCard_ConfirmPage_C::ShowOut()       { ExecuteUbergraph_Card_ConfirmPage(2668); }
void UCard_ConfirmPage_C::SetCustomFocus(){ ExecuteUbergraph_Card_ConfirmPage(2663); }
void UCard_ConfirmPage_C::Designer_OnlyYes(bool OnlyYes_0) { K2Node_CustomEvent_OnlyYes = OnlyYes_0; ExecuteUbergraph_Card_ConfirmPage(602); }
void UCard_ConfirmPage_C::Designer_Focus() { ExecuteUbergraph_Card_ConfirmPage(530); }

FEventReply UCard_ConfirmPage_C::GamepadBackKey()
{
	UE_LOG(LogPBRecompCardConfirm, Verbose, TEXT("Back")); // BP PrintString "Back"
	BroadcastJustClose();
	PBSoundUI_Card(this, TEXT("UI_Back_General"));
	return FEventReply(true); // BP: Handled()
}

FEventReply UCard_ConfirmPage_C::OnKeyDown_0(const FGeometry& MyGeometry, const FKeyEvent& InKeyEvent)
{
	return FEventReply(true); // BP: ReturnValue = Handled()
}

FEventReply UCard_ConfirmPage_C::OnKeyUp_0(const FGeometry& MyGeometry, const FKeyEvent& InKeyEvent)
{
	return FEventReply(true); // BP: ReturnValue = Handled()
}

void UCard_ConfirmPage_C::Set_Info(const FText& MainTitle, const FText& Description, const FText& YesText, const FText& NoText, bool OnlyYesButton, bool BackgroundToNo_0, bool ShouldHandleFocus, const FScriptDelegate& Event_bool_Yes_)
{
	if (TitleBoard_Sub) TitleBoard_Sub->SetTitle(MainTitle);
	if (Text_Discription) Text_Discription->SetText(Description);
	if (ConfirmPageButton_Yes) ConfirmPageButton_Yes->SetText(YesText);
	if (ConfirmPageButton_No) ConfirmPageButton_No->SetText(NoText);
	OnlyYes = OnlyYesButton;
	BackgroundToNo = BackgroundToNo_0;
	Ret_bool_.Empty();
	Ret_bool_.Add(Event_bool_Yes_);
	Designer_OnlyYes(OnlyYes);
	FocusToYes = OnlyYes;
	bShouldHandleFocus = ShouldHandleFocus;
}

void UCard_ConfirmPage_C::Confirm(bool bYes)
{
	HasMadeDesicision = true;
	ShowOut();
	UE_LOG(LogPBRecompCardConfirm, Verbose, TEXT("%s"), bYes ? TEXT("ConfirmPage: OK") : TEXT("ConfirmPage: NO"));
	BroadcastRetBool(bYes);
}

void UCard_ConfirmPage_C::ExecuteUbergraph_Card_ConfirmPage(int32 EntryPoint)
{
	TArray<int32> FlowStack;
	int32 FlowPC = EntryPoint;
	FlowStack.Push(2673);
	goto Dispatch;

Dispatch:
	switch (FlowPC)
	{
	case 15:   goto L_15;    // ShowIn
	case 530:  goto L_530;   // Designer_Focus
	case 602:  goto L_602;   // Designer_OnlyYes
	case 751:  goto L_751;   // BackgroundButton clicked
	case 1245: goto L_1237;  // PreConstruct (entry lands in the nav/color reset region starting at 1237)
	case 2022: goto L_2006;  // Yes clicked (entry lands in sound stmt at 2006: sound + Confirm(true))
	case 2088: goto L_2072;  // Yes focus changed
	case 2153: goto L_2137;  // No clicked (sound back + Confirm(false))
	case 2219: goto L_2213;  // No focus changed
	case 2284: goto L_2268;  // removed from focus path (Delay + refocus region)
	case 2492: goto L_2487;  // Construct (ShowIn if not decided)
	case 2522: goto L_2522;  // Tick
	case 2663: goto L_2339;  // SetCustomFocus (tail entry +20 -> stmt 2643 goto L_2339: refocus)
	case 2668: goto L_1143;  // ShowOut (tail entry +20 -> stmt 2648 goto L_1143: hide)
	case 66:   goto L_66;
	case 97:   goto L_97;
	case 162:  goto L_162;
	case 353:  goto L_353;
	case 887:  goto L_887;
	case 991:  goto L_991;
	case 1081: goto L_1081;
	case 1096: goto L_1096;
	case 1112: goto L_1112;
	case 1127: goto L_1127;
	case 1143: goto L_1143;
	case 2339: goto L_2339;
	case 2507: goto L_2507;
	default: return;
	}

L_15:
	HasMadeDesicision = false;
	FlowStack.Push(66);
	if (!HasFocusedDescendants()) goto L_97;
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_66:
	SetVisibility(ESlateVisibility::Visible); // SetVisibility(0) = Visible
	SetCustomFocus();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_97:
	if (!bShouldHandleFocus) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2673; }
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_108:
	if (!HasMadeDesicision) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2673; }
	ShowIn();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_162:
	if (!LastFocusToYes) goto L_353;
	{
		float T4 = GetAnimationCurrentTime(Focus_True);
		PlayAnimation(Focus_True, T4, 1, EUMGSequencePlayMode::Forward, 1.0f, false);
		float T1 = GetAnimationCurrentTime(Focus_False);
		PlayAnimation(Focus_False, T1, 1, EUMGSequencePlayMode::Reverse, 1.0f, false);
	}
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_353:
	{
		float T2 = GetAnimationCurrentTime(Focus_True);
		PlayAnimation(Focus_True, T2, 1, EUMGSequencePlayMode::Reverse, 1.0f, false);
		float T3 = GetAnimationCurrentTime(Focus_False);
		PlayAnimation(Focus_False, T3, 1, EUMGSequencePlayMode::Forward, 1.0f, false);
	}
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_530:
	if (LastFocusToYes != FocusToYes)
	{
		LastFocusToYes = FocusToYes;
		goto L_162;
	}
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_602:
	if (FALSE_0) FALSE_0->SetVisibility(K2Node_CustomEvent_OnlyYes ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_751:
	if (!BackgroundToNo) goto L_887;
	PBSoundUI_Card(this, TEXT("UI_Back_General"));
	Confirm(false);
	UE_LOG(LogPBRecompCardConfirm, Verbose, TEXT("No")); // BP PrintString "No"
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_883:
	if (!FocusToYes) goto L_991;
	{
		APlayerController* PC2 = UGameplayStatics::GetPlayerController(this, 0);
		if (ConfirmPageButton_Yes && ConfirmPageButton_Yes->SubButton && PC2) ConfirmPageButton_Yes->SubButton->SetUserFocus(PC2);
	}
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_887:
	// (no statements between 887 and 883 in the walk; the click branch falls to L_883 via pop)
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_991:
	{
		APlayerController* PC3 = UGameplayStatics::GetPlayerController(this, 0);
		if (ConfirmPageButton_No && ConfirmPageButton_No->SubButton && PC3) ConfirmPageButton_No->SubButton->SetUserFocus(PC3);
	}
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_1077:
	Designer_Focus();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_1081:
	// target lands inside the Designer_Focus statement (1077..1090); treated as re-entry above
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_1092:
	FocusToYes = false;
	goto L_1096;

L_1096:
	// (jump anchor; no direct statements - falls to dispatch)
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_1108:
	Designer_Focus();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_1112:
	// target inside Designer_Focus statement (1108..1121)
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_1123:
	FocusToYes = true;
	goto L_1127;

L_1127:
	// target inside FocusToYes=true statement (1123..1133)
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_1139:
L_1143:
	SetVisibility(ESlateVisibility::Collapsed); // SetVisibility(1) = Collapsed (ShowOut branch)
	if (!bShouldHandleFocus) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2673; }
	UE_LOG(LogPBRecompCardConfirm, Verbose, TEXT("HasRemove form parent"));
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_1237:
	// PreConstruct region: reset navigation rules + button colors
	if (ConfirmPageButton_Yes && ConfirmPageButton_Yes->SubButton) ConfirmPageButton_Yes->SubButton->SetNavigationRule(EUINavigation::Left, EUINavigationRule::Escape, FName(TEXT("None")));
	if (ConfirmPageButton_No && ConfirmPageButton_No->SubButton) ConfirmPageButton_No->SubButton->SetNavigationRule(EUINavigation::Left, EUINavigationRule::Escape, FName(TEXT("None")));
	if (ConfirmPageButton_No && ConfirmPageButton_No->SubButton) ConfirmPageButton_No->SubButton->SetNavigationRule(EUINavigation::Right, EUINavigationRule::Escape, FName(TEXT("None")));
	if (ConfirmPageButton_Yes && ConfirmPageButton_Yes->SubButton) ConfirmPageButton_Yes->SubButton->SetNavigationRule(EUINavigation::Right, EUINavigationRule::Escape, FName(TEXT("None")));
	if (ConfirmPageButton_Yes && ConfirmPageButton_Yes->SubButton) ConfirmPageButton_Yes->SubButton->SetNavigationRule(EUINavigation::Up, EUINavigationRule::Escape, FName(TEXT("None")));
	if (ConfirmPageButton_No && ConfirmPageButton_No->SubButton) ConfirmPageButton_No->SubButton->SetNavigationRule(EUINavigation::Down, EUINavigationRule::Escape, FName(TEXT("None")));
	if (ConfirmPageButton_Yes && ConfirmPageButton_Yes->SubButton && ConfirmPageButton_No && ConfirmPageButton_No->SubButton) ConfirmPageButton_Yes->SubButton->SetNavigationRuleExplicit(EUINavigation::Down, ConfirmPageButton_No->SubButton);
	if (ConfirmPageButton_No && ConfirmPageButton_No->SubButton && ConfirmPageButton_Yes && ConfirmPageButton_Yes->SubButton) ConfirmPageButton_No->SubButton->SetNavigationRuleExplicit(EUINavigation::Up, ConfirmPageButton_Yes->SubButton);
	if (ConfirmPageButton_Yes) ConfirmPageButton_Yes->SetColor(TrueBotton_NormalColor, TrueBotton_FocusColor, FLinearColor::Transparent);
	if (ConfirmPageButton_No) ConfirmPageButton_No->SetColor(FalseBotton_NormalColor, FalseBotton_FocusColor, FLinearColor::Transparent);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_2006:
	PBSoundUI_Card(this, TEXT("UI_Confirm_General"));
	Confirm(true);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_2072:
	if (!K2Node_ComponentBoundEvent_NewFocused_2) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2673; }
	PBSoundUI_Card(this, TEXT("UI_Focus_General"));
	goto L_1123;

L_2137:
	PBSoundUI_Card(this, TEXT("UI_Back_General"));
	Confirm(false);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_2213:
	if (!K2Node_ComponentBoundEvent_NewFocused) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2673; }
	PBSoundUI_Card(this, TEXT("UI_Focus_General"));
	goto L_1092;

L_2268:
	// BP Delay(0.0s) latent: resumes at the next node on a later tick; approximated as immediate continue.
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_2339:
	// SetCustomFocus tail entry (goto L_2339): refocus the selected button
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
		UConfirmPageButton_C* Target = FocusToYes ? ConfirmPageButton_Yes : ConfirmPageButton_No;
		if (Target && Target->SubButton && PC) Target->SubButton->SetUserFocus(PC);
	}
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_2472:
	if (!HasMadeDesicision) goto L_2507;
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_2487:
	ShowIn();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_2502:
L_2522:
	{
		bool NotFocused = !HasFocusedDescendants();
		bool NotDecided = !HasMadeDesicision;
		if (NotFocused && NotDecided)
		{
			ShowIn();
		}
	}
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_2507:
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2673;

L_2673:
	return;

	// keep bytecode-jump targets referenced (their jumpers live in merged regions)
	if (false) { goto L_108; goto L_883; goto L_1077; goto L_2472; goto L_1108; goto L_1139; goto L_2502; }
}

