// F deep-water port of BP classes PBMainMenuManager_BP_C / PBCustomizeUIManager_BP_C (K2 restored).
// SDK: UPBMainMenuManager_BP_C : UPBMainMenuManager (ULocalPlayerSubsystem),
//      UPBCustomizeUIManager_BP_C : UPBCustomizeUIManager.  The Customize BP adds nothing
// (0 fields / 0 functions in the cooked asset) - an empty subclass is the faithful port.
// MainMenuLayout comes from the native base (UPBMainMenuLayout*, UObject* stacks).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompPBMainMenuManagerBP.generated.h"

class UCommonActivatableWidget;

UCLASS()
class UPBMainMenuManager_BP_C : public UPBMainMenuManager
{
	GENERATED_BODY()

public:
	// BP functions: return the top widget of the three activatable stacks
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void GetTopPromptWidget(UCommonActivatableWidget*& TopPrompt);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void GetTopInGameWidget(UCommonActivatableWidget*& TopInGameMenu);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void GetTopMenuWidget(UCommonActivatableWidget*& OutTopMenuWidget);
};

UCLASS()
class UPBCustomizeUIManager_BP_C : public UPBCustomizeUIManager
{
	GENERATED_BODY()

	// the cooked BP has no fields and no functions; ExitRange lives on the native
	// UPBCustomizeUIManager (restored via PBGenerated patch + placeholder impl)
};
