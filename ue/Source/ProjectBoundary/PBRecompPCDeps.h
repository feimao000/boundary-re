// F deep-water round 4: minimal ports of BP classes that APlayerController_BP_C depends on.
// Their own widget/actor BP assets are NOT extracted yet - only the surface the PC touches is
// declared (documented in k2-estage-progress.md).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompPCDeps.generated.h"

// BP PBCharacter_BP_C: the playable-character BP (see-mesh switching; FirstPersonCameraComponent
// and bIsRescueLocked come from the native APBCharacter base).
UCLASS()
class APBCharacter_BP_C : public APBCharacter
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsRescueLocked = false;

	// BP member read by the third-person camera flow (K2_AttachToComponent parent)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USceneComponent* SpringArmHitDownCamera = nullptr;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ChangeToSeeMesh(bool bSee); // placeholder (asset not extracted)

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	bool IsInCharacterLifeStatus(EPBCharacterLifeStatus InStatus); // placeholder
};

// BP PBGameState_Menu_BP: menu game state holding the level fader widget.
UCLASS()
class APBGameState_Menu_BP_C : public AGameState
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPBUserWidget* FaderWidget = nullptr;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void FaderWidgetShow(); // placeholder
};

// BP PlayerCameraMgr_BP: camera manager with screen-FX modifiers.
UCLASS()
class APlayerCameraMgr_BP_C : public APlayerCameraManager
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void RemoveScreenDamageModifier(); // placeholder

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void RemoveScreenArmorBreakModifier(); // placeholder
};

// BP SetMouseInput: mouse-sensitivity widget.
UCLASS()
class USetMouseInput_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SetADSSensitivity(); // placeholder

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SetCameraSensitivity(); // placeholder
};

// BP InGameOption_V2: in-game settings page.
UCLASS()
class UInGameOption_V2_C : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
};

// BP FreeCamChar: the free-camera pawn.
UCLASS()
class AFreeCamChar_C : public APBCharacter
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void EnteringFreeCam(); // placeholder (asset not extracted)

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void LeavingFreeCam(); // placeholder (asset not extracted)
};

// BP BP_CameraActorDeath: the death-camera actor.
UCLASS()
class ABP_CameraActorDeath_C : public AActor
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void FocusActor(AActor* Actor); // placeholder
};

// BP ChatComponent: chat component (SCS-instanced on the PC BP).
UCLASS()
class UChatComponent_C : public UActorComponent
{
	GENERATED_BODY()
};

// BP battle-board widget classes (BattleMatchBoardClass switch targets).
UCLASS()
class UMG_BattleBoard_InGame_Panel_C : public UPBUserWidget
{
	GENERATED_BODY()
};

// BP UMG_FeedbackWidget_C: in-game feedback page (SDK base UPBFeedbackWidget). Minimal port:
// only its class object is needed by K2_OpenFeedback -> PushInGameMenu(UMG_FeedbackWidget_C).
UCLASS()
class UUMG_FeedbackWidget_C : public UPBFeedbackWidget
{
	GENERATED_BODY()
};

UCLASS()
class UBattleMatchBoard_FFA_V2_C : public UPBUserWidget
{
	GENERATED_BODY()
};
