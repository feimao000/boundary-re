// bp-b (task-10): K2 rewrite of BP class UMG_RoleComponentTitle_C.
#include "PBUIRecompRoleComponentTitle.h"

#include "Animation/WidgetAnimation.h"
#include "Components/TextBlock.h"

void UUMG_RoleComponentTitle_C::NativePreConstruct()
{
	Super::NativePreConstruct();
	K2Node_Event_IsDesignTime = IsDesignTime();   // UWidget::IsDesignTime()
	// BP PreConstruct -> ExecuteUbergraph_UMG_RoleComponentTitle(128)
	ExecuteUbergraph_UMG_RoleComponentTitle(128);
}

void UUMG_RoleComponentTitle_C::FlashOn(bool On)
{
	K2Node_CustomEvent_On = On;
	// BP FlashOn -> ExecuteUbergraph_UMG_RoleComponentTitle(10)
	ExecuteUbergraph_UMG_RoleComponentTitle(10);
}

void UUMG_RoleComponentTitle_C::TintOn(bool On)
{
	K2Node_CustomEvent_On_2 = On;
	// BP TintOn -> ExecuteUbergraph_UMG_RoleComponentTitle(178)
	ExecuteUbergraph_UMG_RoleComponentTitle(178);
}

void UUMG_RoleComponentTitle_C::ExecuteUbergraph_UMG_RoleComponentTitle(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
		if (K2Node_CustomEvent_On)
		{
			// K2 [24]: PlayAnimation(Flash, 0, 0 loops, Forward, 1, false)
			if (Flash) PlayAnimation(Flash, 0.0f, 0, EUMGSequencePlayMode::Forward, 1.0f, false);
		}
		else
		{
			// K2 [76]: PlayAnimation(Flash, 0, 1, Forward, 1, true)
			if (Flash) PlayAnimation(Flash, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, true);
		}
		break;
	case 128:
		if (HANDHELDText) HANDHELDText->SetText(TitleText);
		break;
	case 178:
		if (K2Node_CustomEvent_On_2)
		{
			// K2 [192]: PlayAnimation(Tint, 0, 1, Forward, 1, false)
			if (Tint) PlayAnimation(Tint, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, false);
		}
		else
		{
			// K2 [244]: PlayAnimation(Tint, 0, 1, Reverse, 1, false)
			if (Tint) PlayAnimation(Tint, 0.0f, 1, EUMGSequencePlayMode::Reverse, 1.0f, false);
		}
		break;
	default:
		break;
	}
}
