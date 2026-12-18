// F deep-water port of BP class PBMainMenuManager_BP_C (K2 bytecode restored).
// The three BP getters share one shape (from the disasm):
//   Out = MainMenuLayout->{PromptStack|MenuStack|InGameMenuStack}->GetActiveWidget();
// MainMenuLayout is inherited from the native UPBMainMenuManager (UPBMainMenuLayout*);
// its stack fields are UObject* in the generator output, so they are cast before use.
#include "PBRecompPBMainMenuManagerBP.h"

#include "Widgets/CommonActivatableWidgetContainer.h"

static UCommonActivatableWidget* PBGetStackTop(UObject* Stack)
{
	const UCommonActivatableWidgetContainerBase* Container = Cast<UCommonActivatableWidgetContainerBase>(Stack);
	return Container ? Container->GetActiveWidget() : nullptr;
}

void UPBMainMenuManager_BP_C::GetTopPromptWidget(UCommonActivatableWidget*& TopPrompt)
{
	TopPrompt = MainMenuLayout ? PBGetStackTop(MainMenuLayout->PromptStack) : nullptr;
}

void UPBMainMenuManager_BP_C::GetTopInGameWidget(UCommonActivatableWidget*& TopInGameMenu)
{
	TopInGameMenu = MainMenuLayout ? PBGetStackTop(MainMenuLayout->InGameMenuStack) : nullptr;
}

void UPBMainMenuManager_BP_C::GetTopMenuWidget(UCommonActivatableWidget*& OutTopMenuWidget)
{
	OutTopMenuWidget = MainMenuLayout ? PBGetStackTop(MainMenuLayout->MenuStack) : nullptr;
}
