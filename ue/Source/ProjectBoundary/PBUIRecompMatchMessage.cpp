// bp-b (task-10): K2 rewrite of BP class UMG_MatchMessage_C.
#include "PBUIRecompMatchMessage.h"

#include "Components/WrapBox.h"
#include "Components/WrapBoxSlot.h"
#include "Blueprint/UserWidget.h"

void UUMG_MatchMessage_C::K2_AddMessage(UUserWidget* MessageWidget, EPBMessageLocation InLocation)
{
	// K2: K2Node_Event_MessageWidget := MessageWidget; K2Node_Event_InLocation := InLocation; ExecuteUbergraph(10)
	K2Node_Event_MessageWidget = MessageWidget;
	K2Node_Event_InLocation = static_cast<uint8>(InLocation);
	ExecuteUbergraph_UMG_MatchMessage(10);
}

void UUMG_MatchMessage_C::ExecuteUbergraph_UMG_MatchMessage(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
	{
		// K2: Select on InLocation (Top=0 -> MessageTopList, Bottom=1 -> MessageBottomList, Center=2 -> MessageCenterList)
		UWrapBox* List = nullptr;
		switch (static_cast<EPBMessageLocation>(K2Node_Event_InLocation))
		{
		case EPBMessageLocation::Top: List = MessageTopList; break;
		case EPBMessageLocation::Bottom: List = MessageBottomList; break;
		case EPBMessageLocation::Center: List = MessageCenterList; break;
		default: break;
		}
		if (List && K2Node_Event_MessageWidget)
		{
			UWrapBoxSlot* AddedSlot = List->AddChildToWrapBox(K2Node_Event_MessageWidget);
			if (AddedSlot)
			{
				// K2: SetHorizontalAlignment(2 = Center); SetVerticalAlignment(2 = Center)
				AddedSlot->SetHorizontalAlignment(EHorizontalAlignment::HAlign_Center);
				AddedSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
			}
		}
		break;
	}
	default:
		break;
	}
}
