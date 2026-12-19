// bp-b (task-10): K2 rewrite of WIPMark_A_C / WIPMark_B_C.
#include "PBUIRecompWIPMarks.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"

void UWIPMark_A_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_WIPMark_A(53) -> jump 10
	ExecuteUbergraph_WIPMark_A(53);
}

void UWIPMark_A_C::ExecuteUbergraph_WIPMark_A(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
	case 53:
		// K2 [10]: CanvasPenel_LabelFrench_Text->SetVisibility(0 = Visible)
		if (CanvasPenel_LabelFrench_Text)
		{
			CanvasPenel_LabelFrench_Text->SetVisibility(ESlateVisibility::Visible);
		}
		break;
	default:
		break;
	}
}

void UWIPMark_B_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_WIPMark_B(10) (return only)
	ExecuteUbergraph_WIPMark_B(10);
}

void UWIPMark_B_C::ExecuteUbergraph_WIPMark_B(int32 EntryPoint)
{
	// BP ubergraph: computedjump EntryPoint; return  (no statements for any entry)
}
