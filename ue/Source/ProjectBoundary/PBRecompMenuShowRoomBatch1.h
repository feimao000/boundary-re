// bp-a r41 (round41): Menu/ShowRoom affected-classes batch 1, ported on the round40 fixed bases
// (APBPlayerController_Menu -> APlayerController, APBShowRoomCameraActor -> ACameraActor, ...).
// 1) APBPlayerController_Menu_BP_C  -- BeginPlay -> Delay(0.2s) -> SetInputMode_UIOnlyEx (the repo's
//    documented immediate-continuation Delay approximation; Slate call guarded for commandlets).
// 2) ABP_PBShowRoomCameraActor_ShowRoom_C -- ReceiveTick StartRoll roll + K2_SetCameraMode ->
//    DT_ShowRoomCamDataTable row lerp driven by the camera transition timeline. Asset refs stay null
//    in the cooked port until resave wiring -> the BP guards (IsValid / GetDataTableRowFromName
//    false-branch) keep every block dormant.
// 3) APBGameStateMenu_BP_C -- CreateFaderWidget / FaderWidgetShow -> UBlackFader_C::Fade +
//    FadeOutShowDispatcher (first subscriber of the E-stage dispatcher TODO).
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "PBGenerated.h"
#include "PBRecompMenuShowRoomBatch1.generated.h"

class UBlackFader_C;
class UCard_ConfirmPage_C;
class UUMG_ShootingRangeWidget_C;
class UCameraComponent;
class UTimelineComponent;
class UDataTable;
class USceneComponent;

// Tutorials-level manager actor (SDK field type of APBGameStateMenu_BP_C::TutorialLevelManager; no
// decode draft in this batch -> minimal port stub, E-stage style).
UCLASS()
class ATutorialLevelManager_C : public AActor
{
	GENERATED_BODY()
public:
};

// DT_ShowRoomCamDataTable row. Member names from the BP graph nodes CamRotation_5_EBB6... /
// CamFOV_8_92AF... / CamAperture_10_A6B7... (GUID suffixes dropped; asset wiring null until resave --
// GetDataTableRowFromName then returns false and false-guards the whole camera-mode lerp block).
USTRUCT()
struct FShowRoomCamDataRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FRotator CamRotation;
	UPROPERTY(EditAnywhere)
	float CamFOV = 0.0f;
	UPROPERTY(EditAnywhere)
	float CamAperture = 0.0f;
};

UCLASS()
class APBPlayerController_Menu_BP_C : public APBPlayerController_Menu
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBlackFader_C* FaderWidget = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCard_ConfirmPage_C* ConfirmPage = nullptr;

	virtual void BeginPlay() override;   // BP ReceiveBeginPlay -> entry 52
	void ExecuteUbergraph_PBPlayerController_Menu_BP(int32 EntryPoint);
};

UCLASS()
class ABP_PBShowRoomCameraActor_ShowRoom_C : public APBShowRoomCameraActor
{
	GENERATED_BODY()

public:
	// BP timeline sub-objects (k2conv names: Timeline_1 played by K2_SetCameraMode, Timeline_0 read
	// by the update func). Null until wired to the widget/actor BP timeline assets -> guards.
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTimelineComponent* Timeline_0 = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTimelineComponent* Timeline_1 = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDataTable* DT_ShowRoomCamDataTable = nullptr;
	// timeline float-track value feeding the camera lerp (asset wiring null until resave)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CamPosUpdateAlpha = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool StartRoll = false;
	UPROPERTY(Transient)
	FName K2Node_Event_NewCamMode = NAME_None;
	// BP persistent out-param of K2_AddWorldRotation (FHitResult in the engine; only the member
	// storage matters for the recompiled graph)
	UPROPERTY(Transient)
	FHitResult CallFunc_K2_AddWorldRotation_SweepHitResult;

	virtual void Tick(float DeltaSeconds) override;   // BP ReceiveTick -> entry 723
	void K2_SetCameraMode(FName NewCamMode);          // BP event -> entry 713
	void Timeline_0__UpdateFunc();                    // BP timeline update -> entry 10
	void Timeline_0__FinishedFunc();                  // BP timeline finished -> entry 718
	void ExecuteUbergraph_BP_PBShowRoomCameraActor_ShowRoom(int32 EntryPoint);
};

UCLASS()
class APBGameStateMenu_BP_C : public APBGameState_Menu
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USceneComponent* DefaultSceneRoot = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString ModeName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture* MapTexture = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FText> OptionName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ATutorialLevelManager_C* TutorialLevelManager = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBlackFader_C* FaderWidget = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bTestSecondWeapon = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EPBCharacterSlotType TestSlot = static_cast<EPBCharacterSlotType>(0);
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_ShootingRangeWidget_C* ShootingRangePanel = nullptr;
	// BP custom-event dispatcher EnterTestFieldDelegate (TMulticastInlineDelegate<void()>; FScriptDelegate
	// is the port approximation, same as the GES proxy OnMessageReceived)
	TArray<FScriptDelegate> EnterTestFieldDelegate;

	UBlackFader_C* CreateFaderWidget();
	void FaderWidgetShow();
	void ExitShootingRangeSettingPage();              // BP body: empty (return)
	void EnterTestFieldDelegate__DelegateSignature(); // BP body: empty (return)
};
