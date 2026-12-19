// bp-b (task-10): K2 rewrite of BP class UMG_Widget_Button05_C.
#include "PBUIRecompWidgetButton05.h"

#include "Animation/WidgetAnimation.h"

void UUMG_Widget_Button05_C::NativeDestruct()
{
	Super::NativeDestruct();
	// BP Destruct event -> ExecuteUbergraph_UMG_Widget_Button05(50) -> jump 10
	ExecuteUbergraph_UMG_Widget_Button05(50);
}

void UUMG_Widget_Button05_C::Hover()
{
	if (Anim_OnHover)
	{
		PlayAnimationForward(Anim_OnHover, 1.0f, false);
	}
}

void UUMG_Widget_Button05_C::Unhover()
{
	if (Anim_OnHover)
	{
		PlayAnimationReverse(Anim_OnHover, 1.0f, false);
	}
}

void UUMG_Widget_Button05_C::Select()
{
	// BP Select: return; (empty)
}

void UUMG_Widget_Button05_C::Unselect()
{
	// BP Unselect: return; (empty)
}

void UUMG_Widget_Button05_C::ExecuteUbergraph_UMG_Widget_Button05(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 50:
	case 10:
		// K2 [10]: PlayAnimationReverse(Anim_OnHover, 1.0f, true)  (bRestoreState = true)
		if (Anim_OnHover)
		{
			PlayAnimationReverse(Anim_OnHover, 1.0f, true);
		}
		break;
	default:
		break;
	}
}
