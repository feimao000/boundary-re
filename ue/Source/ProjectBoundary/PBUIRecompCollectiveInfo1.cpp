// bp-b (task-10): K2 rewrite of BP class UMG_CollectiveInfo1_C.
#include "PBUIRecompCollectiveInfo1.h"

#include "Components/Image.h"
#include "Animation/WidgetAnimation.h"

void UUMG_CollectiveInfo1_C::NativePreConstruct()
{
	Super::NativePreConstruct();
	K2Node_Event_IsDesignTime = IsDesignTime();   // UWidget::IsDesignTime()
	// BP PreConstruct -> ExecuteUbergraph_UMG_CollectiveInfo1(81)
	ExecuteUbergraph_UMG_CollectiveInfo1(81);
}

void UUMG_CollectiveInfo1_C::ExecuteUbergraph_UMG_CollectiveInfo1(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 81:
		// K2 [81]: PlayAnimation(Flash, 0.0f, 0 loops, Forward, 1.0f, false) then fall into L_10
		if (Flash)
		{
			PlayAnimation(Flash, 0.0f, 0, EUMGSequencePlayMode::Forward, 1.0f, false);
		}
		// fallthrough
	case 10:
		// K2 [10]: Coins->SetColorAndOpacity(FLinearColor(0.013702, 0.068478, 0.177888, 1.0f))
		if (Coins)
		{
			Coins->SetColorAndOpacity(FLinearColor(0.013702f, 0.068478f, 0.177888f, 1.0f));
		}
		break;
	default:
		break;
	}
}
