// bp-b (task-10): K2 rewrite of BP class UMG_Widget_MenuTitleSub_C.
// K2:
//   ExecuteUbergraph: [10] FText T := TextToUpper(MainTitle); [47] Text_MainTitle->SetText(T); [92] return
//   PreConstruct: K2Node_Event_IsDesignTime := IsDesignTime; ExecuteUbergraph(10)
//   SetInfo(MainTitle): MainTitle := <param>; TextToUpper(MainTitle); Text_MainTitle->SetText(T)
#include "PBUIRecompMenuTitleSub.h"

#include "Components/TextBlock.h"
#include "Kismet/KismetTextLibrary.h"

void UUMG_Widget_MenuTitleSub_C::NativePreConstruct()
{
	Super::NativePreConstruct();
	K2Node_Event_IsDesignTime = IsDesignTime();   // UWidget::IsDesignTime()
	ExecuteUbergraph_UMG_Widget_MenuTitleSub(10);
}

void UUMG_Widget_MenuTitleSub_C::SetInfo(const FText& InTitle)
{
	// K2 [0]: let MainTitle MainTitle := MainTitle (member := parameter)
	MainTitle = InTitle;
	ExecuteUbergraph_UMG_Widget_MenuTitleSub(10);
}

void UUMG_Widget_MenuTitleSub_C::ExecuteUbergraph_UMG_Widget_MenuTitleSub(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
	{
		const FText Upper = UKismetTextLibrary::TextToUpper(MainTitle);
		if (Text_MainTitle)
		{
			Text_MainTitle->SetText(Upper);
		}
		break;
	}
	default:
		break;
	}
}
