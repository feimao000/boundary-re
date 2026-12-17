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
class UBlackFader_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	void Fade(float PlaybackSpeed);
};

UCLASS()
class UUMG_CommonSetting_C : public UPBCommonSettingWidget
{
	GENERATED_BODY()
};

UCLASS()
class UUMG_CommonSetting_InRange_C : public UPBCommonSettingWidget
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
class UCard_ConfirmPage_C : public UPBCommonActivatableWidget
{
	GENERATED_BODY()

public:
	void Set_Info(const FText& MainTitle, const FText& Description, const FText& YesText, const FText& NoText, bool OnlyYesButton, bool BackgroundToNo_0, bool ShouldHandleFocus, const FScriptDelegate& Event_bool_Yes_);

	// E-stage stub stand-in for the BP multicast delegate field JustClose
	TArray<FScriptDelegate> JustClose;
};

UCLASS()
class UUMG_Chat_InMatching_C : public UPBUserWidget
{
	GENERATED_BODY()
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
