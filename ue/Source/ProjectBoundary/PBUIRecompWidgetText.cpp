// bp-b (task-10): K2 rewrite of BP class UMG_Widget_Text_C (scripted UFunctions, no ubergraph).
// K2 bodies:
//   SetText(InText): CommonTextBlock_ItemName->SetText(InText);
//   Hover():         PlayAnimationForward(Anim_OnHover, 1.0f, false);
//   Unhover():       PlayAnimationReverse(Anim_OnHover, 1.0f, false);
#include "PBUIRecompWidgetText.h"

#include "CommonTextBlock.h"
#include "Animation/WidgetAnimation.h"

void UUMG_Widget_Text_C::SetText(const FText& InText)
{
	if (CommonTextBlock_ItemName)
	{
		CommonTextBlock_ItemName->SetText(InText);
	}
}

void UUMG_Widget_Text_C::Hover()
{
	if (Anim_OnHover)
	{
		PlayAnimationForward(Anim_OnHover, 1.0f, false);
	}
}

void UUMG_Widget_Text_C::Unhover()
{
	if (Anim_OnHover)
	{
		PlayAnimationReverse(Anim_OnHover, 1.0f, false);
	}
}
