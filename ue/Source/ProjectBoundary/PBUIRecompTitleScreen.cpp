// bp-b (task-10): K2 rewrite of BP class TitleScreen_C.
#include "PBUIRecompTitleScreen.h"

#include "Animation/WidgetAnimation.h"

void UTitleScreen_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_TitleScreen(62) -> jump 10
	ExecuteUbergraph_TitleScreen(62);
}

void UTitleScreen_C::ExecuteUbergraph_TitleScreen(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
	case 62:
		// K2 [10]: PlayAnimation(Title, 0.0f, 1, Forward, 1.0f, false)
		if (Title)
		{
			PlayAnimation(Title, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, false);
		}
		break;
	default:
		break;
	}
}
