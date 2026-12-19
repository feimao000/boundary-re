// bp-b (task-10): K2 rewrite of the "Squad" widget family (see header for asset/entry map).
#include "PBUIRecompSquadWidgets.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"

// ---------------- UMG_SquadHeader_C ----------------
void UUMG_SquadHeader_C::NativePreConstruct()
{
	Super::NativePreConstruct();
	K2Node_Event_IsDesignTime = IsDesignTime();   // UWidget::IsDesignTime()
	// BP PreConstruct -> ExecuteUbergraph_UMG_SquadHeader(81) -> jump 10
	ExecuteUbergraph_UMG_SquadHeader(81);
}

void UUMG_SquadHeader_C::UpdateCurrentCoPlayerNum(const FText& InText)
{
	// K2 body: CurrentMemberNumber->SetText(InText)
	if (CurrentMemberNumber)
	{
		CurrentMemberNumber->SetText(InText);
	}
}

void UUMG_SquadHeader_C::ExecuteUbergraph_UMG_SquadHeader(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
	case 81:
		// K2 [10]: Image_2->SetColorAndOpacity(structconst<LinearColor>(0.013702, 0.068478, 0.177888, 1.0))
		if (Image_2)
		{
			Image_2->SetColorAndOpacity(FLinearColor(0.013702f, 0.068478f, 0.177888f, 1.0f));
		}
		break;
	default:
		break;
	}
}

// ---------------- UMG_SquadShortInfoInArmory_C ----------------
void UUMG_SquadShortInfoInArmory_C::K2_SetSquadMember()
{
	// BP K2_SetSquadMember -> ExecuteUbergraph_UMG_SquadShortInfoInArmory(10)
	ExecuteUbergraph_UMG_SquadShortInfoInArmory(10);
}

void UUMG_SquadShortInfoInArmory_C::ExecuteUbergraph_UMG_SquadShortInfoInArmory(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
		// K2 [10]: context(UMG_SquadHeader, +32, ...) -> final UpdateCurrentCoPlayerNum(SquadUI.CurrentMemberCountText)
		if (UMG_SquadHeader)
		{
			UMG_SquadHeader->UpdateCurrentCoPlayerNum(SquadUI.CurrentMemberCountText);
		}
		break;
	default:
		break;
	}
}

// ---------------- UMG_SquadShortInfoInAssignment_C ----------------
void UUMG_SquadShortInfoInAssignment_C::K2_SetSquadMember()
{
	// BP K2_SetSquadMember -> ExecuteUbergraph_UMG_SquadShortInfoInAssignment(10)
	ExecuteUbergraph_UMG_SquadShortInfoInAssignment(10);
}

void UUMG_SquadShortInfoInAssignment_C::ExecuteUbergraph_UMG_SquadShortInfoInAssignment(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
		if (UMG_SquadHeader)
		{
			UMG_SquadHeader->UpdateCurrentCoPlayerNum(SquadUI.CurrentMemberCountText);
		}
		break;
	default:
		break;
	}
}

// ---------------- UMG_OtherJointSquad_C ----------------
void UUMG_OtherJointSquad_C::NativePreConstruct()
{
	Super::NativePreConstruct();
	K2Node_Event_IsDesignTime = IsDesignTime();   // UWidget::IsDesignTime()
	// BP PreConstruct -> ExecuteUbergraph_UMG_OtherJointSquad(10) -> return
	ExecuteUbergraph_UMG_OtherJointSquad(10);
}

void UUMG_OtherJointSquad_C::ExecuteUbergraph_UMG_OtherJointSquad(int32 EntryPoint)
{
	// BP ubergraph: computedjump EntryPoint; return  (no statements for any entry)
}

// ---------------- UMG_SquadSearchList_C ----------------
void UUMG_SquadSearchList_C::PlaySearchingAnim()
{
	// BP PlaySearchingAnim -> ExecuteUbergraph_UMG_SquadSearchList(10) -> return
	ExecuteUbergraph_UMG_SquadSearchList(10);
}

void UUMG_SquadSearchList_C::ExecuteUbergraph_UMG_SquadSearchList(int32 EntryPoint)
{
	// BP ubergraph: computedjump EntryPoint; return  (no statements for any entry)
}
