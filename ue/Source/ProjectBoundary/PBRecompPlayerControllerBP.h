// F deep-water round 4 port of BP class PlayerController_BP_C (K2 bytecode restored; replaces PBRecompStubs stub).
// SDK: APlayerController_BP_C : APBPlayerController.  Field list from the Dumper-7 SDK dump.
// Round 4 covers the 40 real-body functions; the 46 ubergraph-routed flows (K2_*/Notify*/camera starts/
// SetInputValue/BackMainWidget) keep TODO(F-r5) bodies pending the ubergraph entry transcription
// (recovered bytecode on disk: RE/out/k2cpp/stub8_fix/PlayerController_BP__*.dis.txt).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompPlayerControllerBP.generated.h"

class UChatComponent_C;
class UFinalBattleBoard_V2_C;
class USetMouseInput_C;
class UInGameOption_V2_C;
class APBCharacter_BP_C;
class AFreeCamChar_C;
class ABP_CameraActorDeath_C;
class UCard_ConfirmPage_C;
class UCameraModifier;
class UCurveFloat;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPBRecompPCCloseWidget);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPBRecompPCCanWarmUp);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPBRecompPCStartWaitingToJoin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPBRecompPCShowGameBoardWidget);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPBRecompPCShowTrainingWidget);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPBRecompPCShowOptionDispatcher, bool, Open);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPBRecompPCTempCaller, bool, bConfirm);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPBRecompPCBlueprintInteract);

UCLASS()
class APlayerController_BP_C : public APBPlayerController
{
	GENERATED_BODY()

public:
	// ---- BP members (SDK field list) ----
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UChatComponent_C* ChatComponent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPBUserWidget* BattleMatchInfor = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPBUserWidget* FinalBattleBoard = nullptr; // SDK: UFinalBattleBoard_V2_C (not ported)

	UPROPERTY(BlueprintAssignable)
	FPBRecompPCCloseWidget CloseWideget;

	UPROPERTY(BlueprintAssignable)
	FPBRecompPCCanWarmUp CanWarmUp;

	UPROPERTY(BlueprintAssignable)
	FPBRecompPCStartWaitingToJoin StartWaitingToJoin;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPBMainMenuWidget* CSTMWidget = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPBUserWidget* WinnerWidget = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bWaitToStart = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bWarmupEnd = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Pitch = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Yaw = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TurnRate = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float LookUpRate = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UPBUserWidget> WinnerWidgetClass = nullptr;

	UPROPERTY(BlueprintAssignable)
	FPBRecompPCShowGameBoardWidget ShowGameBoardWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USetMouseInput_C* SetMouseSensitivity = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MouseY = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MouseX = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DyingCamraTurnRate = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DyingCameraLookUpRate = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DyingCameraPitch = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DyingCameraYaw = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCurveFloat* FOVMap = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsInTutorialLevel = false;

	UPROPERTY(BlueprintAssignable)
	FPBRecompPCShowTrainingWidget ShowTrainingWidget;

	UPROPERTY(BlueprintAssignable)
	FPBRecompPCShowOptionDispatcher ShowOptionDispatcher;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UObject* HackEnterTutorial = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float InputF = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float InputU = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float InputR = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool HasInput = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector LocalInputVector = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsInDyingCameraState = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APBCharacter* BP_KillCamFocusTemp = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCard_ConfirmPage_C* ConfirmPage = nullptr;

	UPROPERTY(BlueprintAssignable)
	FPBRecompPCTempCaller TempCaller;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInGameOption_V2_C* InGameOption = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInGameOption_V2_C* RoleSelectionWidget = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCameraModifier* modifyCam = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCameraModifier* modifyCamShadow = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCameraModifier* modifyCamAO = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCameraModifier* modifyCamReflect = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UObject* Tool = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UObject* VoxelWorld = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float VoxelSize = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float VoxelLocationOffset = 0.0f;

	UPROPERTY(BlueprintAssignable)
	FPBRecompPCBlueprintInteract BlueprintInteract;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APBCharacter_BP_C* OriginalPlayerCharacter = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AFreeCamChar_C* FreeCamChar = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bFocusingControlledCharacter = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 PendingVoxelWorldCount = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ABP_CameraActorDeath_C* DeathCameraActor = nullptr;

	// members used by the restored function bodies (BP instance variables)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsDisplay = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UUserWidget> battleBoardClass = nullptr;

	FTimerHandle LeaveTestWeaponTimerHandle;

	// Persistent ubergraph-local event payload (the BP routing stub writes it before ExecuteUbergraph).
	float K2Node_Event_DeltaTime = 0.0f;
	FConfirmInfo K2Node_Event_info;
	bool K2Node_CustomEvent_ToFreeCam = false;
	bool K2Node_CustomEvent_bYes = false;
	APBPlayerState* K2Node_Event_KillerPlayerState = nullptr;

	// ---- BP functions implemented from bytecode (round 4) ----
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void BP_NotifyStopKillCamera();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void BP_NotifyStopThreePersonCamera();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void BP_UpdateKillCamera(float DeltaTime);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void CanShowFader();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ClearScreenFX();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void DisableOutlineWithFocuseCharacter();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void EnableOutlineWithFocuesCharacter();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void GetBattleMatchBoardClass(TSubclassOf<UUserWidget>& battleBoardClassOut);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void GetKillCameraTargetPoint(FVector& TargetPoint);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void GetVoxelBallBuildSpec(float HowFarInfront, float HowBig, FVector& Location, FVector& Direction, float& Size);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void IsGamePlaying(bool& Display);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	bool IsShowGameOption(bool& Result);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ReadyLeaveTestWeapon();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Reset_View_Target_on_Close_Option();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SetADSSensitivityDown();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SetADSSensitivityUp();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SetCameraSensitivityDown();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SetCameraSensitivityUp();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Show_Scoreboard(bool NewShow);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ShowDisplayMap();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void StartControlledPawnThridPersonCamera();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void StopControlledPawnThirdPersonCamera();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void UpdateControlledPawnThirdPersonCamera();

	// referenced by name via K2_SetTimer (ReadyLeaveTestWeapon) - needs reflection
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void LeaveTestWeaponLevel();

	// ---- BP functions deferred to round 5 (ubergraph-routed; TODO(F-r5)) ----
	void BP_NotifyStartKillCamera();
	void BP_NotifyStartThreePersonCamera();
	void SetInputValue();
	void BackMainWidget();
	void ShowCursor();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void EventOnMatchEnd();
	void Event_CheckInput();
	void K2_BeginRoleSelection();
	void K2_CloseScoreBoardForKeyboard();
	void K2_ControllerClientRestart();
	void K2_EndRoleSelection();
	void K2_EnterObserverState();
	void K2_ExitObserverState();
	void K2_NotifyBeKilled(APBPlayerState* KillerPlayerState, APBPlayerState* KilledPlayerState, UObject* KillerDamageType, EPBHitZone HitZone, UObject* InInstigatorRenderTarget, UObject* InInstigatorTexture);
	void K2_OnMVPShowStart_Experiment();
	void K2_OnMVPShowStop_Experiment();
	void K2_OpenExitTutorial();
	void K2_OpenFeedback();
	void K2_OpenInGameSelectRole();
	void K2_PawnReplicatedPossess();
	void K2_PawnReplicatedUnpossess();
	void K2_PressedScoreBoard();
	void K2_StartThirdPersonCamera();
	void K2_StopThirdPersonCamera();
	void LaunchFreeCam();
	void NotifyClearInterface();
	void NotifyEndWarmUp();
	void NotifyFirstTimeInGame();
	void NotifyOnConfirmMessageShowUp(const FConfirmInfo& info);
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void NotifyStartKillCamera();
	void NotifyStartWarmUp();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void NotifyStopKillCamera();
	void NotifyUpdateKillCamera(float DeltaTime);
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void OnConfirmFromUI(bool bYes);
	void OnScoreBoardDestruct();
	void HandleConfirmLeaveGAME();
	void HandleVoxel(bool bAdd, const FVector& Location, const FVector& Direction, float Size);
	void SendVoxelEditHistory();
	void ShowSelectWeaponWidget();
	void SwitchPossessMultiCast(bool ToFreeCam);
	void VoxelReady();
	void CheckVoxelReady();
	void BlockedUserInGAME();
	void PossessOn();
	void LeaveTutorialLevel();
	void BP_UpdateThreePersonCamera();

	// ---- round 6 additions (routing functions that were missing from the round-4 header) ----
	void CloseOptionMenu();
	void InpActEvt_AddAimSensitivity_K2Node_InputActionEvent();
	void InpActEvt_AddCameraSensitivity_K2Node_InputActionEvent();
	void InpActEvt_ReduceAimSensitivity_K2Node_InputActionEvent();
	void InpActEvt_ReduceCameraSensitivity_K2Node_InputActionEvent();
	void InpActEvt_U_K2Node_InputKeyEvent();
	void InpActEvt_Y_K2Node_InputKeyEvent();
	void ServerHasInput();
	void ServerHaveNoInput();
	void ServerVoxelReady();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;

	void ExecuteUbergraph_PlayerController_BP(int32 EntryPoint);

	// BP ubergraph [2419..2595]: destroy/tick-off/detach/location-reset of DeathCameraActor
	// (shared by K2_ControllerClientRestart[2439], ReceiveEndPlay/MVPShowStart via jump 2363)
	void TeardownDeathCameraActor();
	// BP ubergraph [4812..5162]: bind OnMatchEnd + local-controller spawn of DeathCameraActor + SetMouseInput widget
	void BeginPlaySetup();
	// BP ubergraph [1629..1869]: GetBattleMatchBoardClass -> Create -> BattleMatchInfor -> Show_Scoreboard(true)
	void CreateAndShowBattleMatchBoard();
};
