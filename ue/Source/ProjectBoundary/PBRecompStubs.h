// E-stage stubs for BP classes that PBPlayerController_Range_BP depends on.
// They are NOT part of the 31-class rewrite set; only the members used by the port exist.
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "Subsystems/LocalPlayerSubsystem.h"
#include "PBRecompStubs.generated.h"

class UCommonActivatableWidget;

UCLASS()
class APlayerController_BP_C : public APBPlayerController
{
	GENERATED_BODY()
};

UCLASS()
class UUMG_InGameUI_HitTargetFeedbackFork_C : public UPBUserWidget
{
	GENERATED_BODY()
};

UCLASS()
class UPBCustomizeUIManager_BP_C : public ULocalPlayerSubsystem
{
	GENERATED_BODY()

public:
	void ExitRange(float Time);
};

UCLASS()
class UPBMainMenuManager_BP_C : public ULocalPlayerSubsystem
{
	GENERATED_BODY()

public:
	void PushInGameMenu(TSubclassOf<UCommonActivatableWidget> WidgetClass);
};

UCLASS()
class UFL_PlaySoundFunction_C : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	static void TriggerEventUISound(FName InSoundEffectID, UObject* __WorldContext);
	static void StopCurrentBGMusic(UObject* __WorldContext);
	static void ClearAllSoundsAndVoices(UObject* __WorldContext);
	static void TriggerEvent_GameMusic(FName InMusicEventID, UObject* __WorldContext);
};



UCLASS()
class UCountDown_C : public UPBUserWidget
{
	GENERATED_BODY()
};

UCLASS()
class UEffect_SubWinBoard_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	void Init(FName FinishAnimationName);
	void StartShow();
};

UCLASS()
class UEffect_WinBoard_C : public UPBUserWidget
{
	GENERATED_BODY()
};

UCLASS()
class UUI_MenuTitle_Small_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	void SetTitle(const FText& InTitle);
};

UCLASS()
class UUMG_SettingBase_C : public UPBSettingWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UPBAdvancedSwitcher* MainSwitcher = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UPBAdvancedSwitcher* SettingSwitcher = nullptr;

	// BP multicast delegates on the settings base (TArray<FScriptDelegate> approximation, same as Card)
	TArray<FScriptDelegate> OnShowControllerButtonSettingEvent;
	TArray<FScriptDelegate> OnTryBackEvent;

	void InitializeSwitcher();
	void RestoreFocus();
	void CheckNeedToSave(const FScriptDelegate& InHoldEvent);
	void CallNotifyShowReset();
	void CallNotifyTrySave();
	void TrySave();
};

UCLASS()
class UUMG_SettingPageBase_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidget* FocusOptionWidget = nullptr;

	void InitializeFocus();
};
