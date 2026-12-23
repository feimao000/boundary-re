// E-stage port of BP class BlackFader_C (from K2 rewrite / SDK type map).
#include "PBRecompBlackFader.h"

#include "Components/BackgroundBlur.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Animation/WidgetAnimation.h"
#include "Blueprint/WidgetBlueprintLibrary.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBRecompBlackFader, Log, All);

void UBlackFader_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_BlackFader(102)
	ExecuteUbergraph_BlackFader(102);
}

void UBlackFader_C::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	// BP Tick -> ExecuteUbergraph_BlackFader(158) (branch is empty in the BP)
	ExecuteUbergraph_BlackFader(158);
}

void UBlackFader_C::CustomEvent_0()
{
	// BP CustomEvent -> ExecuteUbergraph_BlackFader(163)
	ExecuteUbergraph_BlackFader(163);
}

void UBlackFader_C::CustomEvent_1()
{
	// Bound to the FadeOut animation's finished event by the ubergraph.
	ExecuteUbergraph_BlackFader(163);
}

void UBlackFader_C::ExecuteUbergraph_BlackFader(int32 EntryPoint)
{
	FWidgetAnimationDynamicEvent K2Node_CreateDelegate_OutputDelegate;

	switch (EntryPoint)
	{
	case 97: goto L_97;   // PreConstruct branch (empty)
	case 102: goto L_102; // Construct branch: bind animation-finished -> CustomEvent_1
	case 158: goto L_97;  // Tick branch (same empty branch)
	case 163: goto L_163; // CustomEvent branch: hide + debug print
	default: return;
	}

L_10:
	SetVisibility(ESlateVisibility::Hidden);
	// BP: PrintString(this, "close fader ", ...) - a dev print; mapped to UE_LOG instead of on-screen text
	UE_LOG(LogPBRecompBlackFader, Verbose, TEXT("close fader"));
	goto L_168;

L_97:
	// empty branch
	goto L_168;

L_102:
	K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("CustomEvent_1")));
	// BP guarantees FadeOut is its own compiled sub-object animation; our C++ port has it as a
	// UPROPERTY that is null until wired, so guard instead of dereferencing null.
	if (FadeOut)
	{
		BindToAnimationFinished(FadeOut, K2Node_CreateDelegate_OutputDelegate);
	}
	goto L_168;

L_163:
	goto L_10;

L_168:
	return;
}

void UBlackFader_C::Fade(float PlaybackSpeed)
{
	SetVisibility(ESlateVisibility::Visible);
	if (FadeOut)
	{
		PlayAnimation(FadeOut, 0.0f, 1, EUMGSequencePlayMode::Forward, PlaybackSpeed, false);
	}
}

void UBlackFader_C::Fade_Out_Show_Func()
{
	// BP: FadeOutShowDispatcher.Broadcast(). r41: the dispatcher is a real member now (FScriptDelegate
	// port approximation; APBGameStateMenu_BP_C::FaderWidgetShow is the first Clear() consumer).
	uint8 ZeroParamScratch = 0;   // zero-param UFUNCTION: ProcessEvent never reads the params block
	for (const FScriptDelegate& D : FadeOutShowDispatcher)
	{
		if (D.IsBound())
		{
			D.ProcessDelegate<UObject>(&ZeroParamScratch);
		}
	}
}

void UBlackFader_C::Fade_In()
{
	SetVisibility(ESlateVisibility::Visible);
	if (FadeIn)
	{
		PlayAnimationTimeRange(FadeIn, 0.0f, 1.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, false);
	}
}

void UBlackFader_C::Fade_Out()
{
	SetVisibility(ESlateVisibility::Visible);
	if (FadeOut)
	{
		PlayAnimation(FadeOut, 1.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, false);
	}
}
