// bp-b (task-10): K2 rewrite of BP class UMG_Widget_GeneralFocus_C.
// K2 bodies (with PushExecutionFlow(79)/(67) return addresses resolved by hand):
//   Focus():   SetVisibility(3 = HitTestInvisible); PlayAnimation(FocusOn, 0.0f, 1, Forward, InPlaySpeed, false);
//   Unfocus(): SetVisibility(1 = Collapsed);        PlayAnimationReverse(FocusOn, InPlaySpeed, false);
#include "PBUIRecompWidgetGeneralFocus.h"

#include "Animation/WidgetAnimation.h"

void UUMG_Widget_GeneralFocus_C::Focus()
{
	SetVisibility(ESlateVisibility::HitTestInvisible);
	if (FocusOn)
	{
		PlayAnimation(FocusOn, 0.0f, 1, EUMGSequencePlayMode::Forward, InPlaySpeed, false);
	}
}

void UUMG_Widget_GeneralFocus_C::Unfocus()
{
	SetVisibility(ESlateVisibility::Collapsed);
	if (FocusOn)
	{
		PlayAnimationReverse(FocusOn, InPlaySpeed, false);
	}
}
