// bp-b (task-10): K2 rewrite of BP class UMG_FieldModPopUp_C.
#include "PBUIRecompFieldModPopUp.h"

void UUMG_FieldModPopUp_C::K2_HideTip()
{
	// BP K2_HideTip -> ExecuteUbergraph_UMG_FieldModPopUp(31) -> jump 10
	ExecuteUbergraph_UMG_FieldModPopUp(31);
}

void UUMG_FieldModPopUp_C::ExecuteUbergraph_UMG_FieldModPopUp(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
	case 31:
		SetVisibility(ESlateVisibility::Hidden);   // K2 SetVisibility(2)
		break;
	default:
		break;
	}
}
