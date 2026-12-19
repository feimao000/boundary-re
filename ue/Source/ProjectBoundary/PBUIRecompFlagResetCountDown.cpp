// bp-b (task-10): K2 rewrite of BP class UMG_FlagResetCountDown_C.
// K2 ubergraph:
//   [10] letbool bValid := IsValid(ResetingFlag); ifnot bValid goto 181;
//   [53] FText T := Conv_FloatToText(ResetingFlag->ResetRemainingTime, HalfToEven, false, true, 1, 324, 0, 3);
//   [136] TextBlock_ResetTime->SetText(T);
//   L_181: return
// Tick: K2Node_Event_MyGeometry := MyGeometry; K2Node_Event_InDeltaTime := InDeltaTime;
//       ExecuteUbergraph_UMG_FlagResetCountDown(10)
#include "PBUIRecompFlagResetCountDown.h"

#include "CommonTextBlock.h"
#include "Kismet/KismetTextLibrary.h"

void UUMG_FlagResetCountDown_C::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	// BP Tick event stores the frame args, then enters the ubergraph at 10.
	K2Node_Event_MyGeometry = MyGeometry;
	K2Node_Event_InDeltaTime = InDeltaTime;
	ExecuteUbergraph_UMG_FlagResetCountDown(10);
}

void UUMG_FlagResetCountDown_C::ExecuteUbergraph_UMG_FlagResetCountDown(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
		// IsValid(ResetingFlag) (KismetSystemLibrary::IsValid)
		if (IsValid(ResetingFlag) && TextBlock_ResetTime)
		{
			const FText Text = UKismetTextLibrary::Conv_FloatToText(
				ResetingFlag->ResetRemainingTime, ERoundingMode::HalfToEven, false, true, 1, 324, 0, 3);
			TextBlock_ResetTime->SetText(Text);
		}
		break;
	default:
		break;
	}
}
