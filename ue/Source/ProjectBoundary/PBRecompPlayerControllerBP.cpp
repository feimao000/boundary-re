// F deep-water round 4 port of BP class PlayerController_BP_C (K2 bytecode restored).
#include "PBRecompPlayerControllerBP.h"
#include "PBRecompPCDeps.h"
#include "PBRecompSettingDeps.h"

#include "Camera/CameraComponent.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/TextBlock.h"
#include "Curves/CurveFloat.h"
#include "Engine/LevelStreaming.h"
#include "Engine/World.h"
#include "GameFramework/GameState.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/KismetMathLibrary.h"
#include "Subsystems/SubsystemBlueprintLibrary.h"
#include "PBRecompFLPlaySoundFunction.h"
#include "PBRecompPBMainMenuManagerBP.h"
#include "PBRecompCardConfirmPage.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBRecompPCBP, Log, All);

// smoke-visible call records for the round-17 aim-sensitivity input actions
int32 GPBRecompPCAimSensClearUpCalls = 0;
int32 GPBRecompPCAimSensClearDownCalls = 0;
int32 GPBRecompPCCloseOptionCalls = 0;
int32 GPBRecompPCHandleVoxelCalls = 0;
bool GPBRecompPCHandleVoxelLastAdd = false;

// ---- camera helpers shared by the restored bodies ----

static FRotator PBForwardToRotator(const FVector& Forward)
{
	// BP: BreakVector + NearlyEqual(0.001) selects + DegAtan2 + Square/Sqrt + MakeRotator(0, pitch, yaw)
	const double X = FMath::IsNearlyEqual(Forward.X, 0.0f, 0.001f) ? 0.0f : Forward.X;
	const double Y = FMath::IsNearlyEqual(Forward.Y, 0.0f, 0.001f) ? 0.0f : Forward.Y;
	const double Z = FMath::IsNearlyEqual(Forward.Z, 0.0f, 0.001f) ? 0.0f : Forward.Z;
	const double Yaw = FMath::RadiansToDegrees(FMath::Atan2(Y, X));
	const double Pitch = FMath::RadiansToDegrees(FMath::Atan2(Z, FMath::Sqrt(Y * Y + X * X)));
	return FRotator(0.0, Pitch, Yaw); // BP MakeRotator(Roll=0, Pitch, Yaw)
}

void APlayerController_BP_C::BP_NotifyStopKillCamera()
{
	// BP: AllyCameraComponent->K2_SetRelativeTransform(MakeTransform(...)) - camera reset to a
	// fixed relative pose; exact literals elided in the k2cpp draft (TODO(F-r5): read raw disasm).
	if (AllyCameraComponent)
	{
		const FTransform ResetXform(FRotator::ZeroRotator, FVector::ZeroVector, FVector::OneVector);
		AllyCameraComponent->SetRelativeTransform(ResetXform, false, nullptr, ETeleportType::None);
	}
}

void APlayerController_BP_C::BP_NotifyStopThreePersonCamera()
{
	// BP: !(IsShowGameOption) && IsLocalPlayerController -> restore view target + ChangeToSeeMesh(false);
	// always SetViewTargetWithBlend(character, 0)
	bool Result = false;
	const bool bOptionShown = IsShowGameOption(Result);
	if (!bOptionShown && IsLocalPlayerController())
	{
		if (IsValid(KillCamFocusActor))
		{
			APBCharacter* PBChar = GetPBCharacter();
			if (PBChar)
			{
				SetViewTargetWithBlend(PBChar, 0.5f, EViewTargetBlendFunction::VTBlend_Linear, 0.0f, false);
			}
		}
		APBCharacter* PBChar2 = GetPBCharacter();
		if (PBChar2)
		{
			APBCharacter_BP_C* AsBP = Cast<APBCharacter_BP_C>(PBChar2);
			if (AsBP) AsBP->ChangeToSeeMesh(false);
		}
	}
	APBCharacter* PBChar3 = GetPBCharacter();
	if (PBChar3)
	{
		SetViewTargetWithBlend(PBChar3, 0.0f, EViewTargetBlendFunction::VTBlend_Linear, 0.0f, false);
	}
}

void APlayerController_BP_C::BP_UpdateKillCamera(float DeltaTime)
{
	// BP: TargetPoint = GetKillCameraTargetPoint; aim AllyCamera at it (RLerp 0.1);
	// FOV = FOVMap(VSize(DeltaVector)) via FInterpTo(3.0)
	if (!AllyCameraComponent || !FOVMap) return;
	FVector TargetPoint(ForceInit);
	GetKillCameraTargetPoint(TargetPoint);
	const FVector DeltaVector = TargetPoint - AllyCameraComponent->GetComponentLocation();
	const FRotator Current = AllyCameraComponent->GetComponentRotation();
	const FRotator Desired = PBForwardToRotator(DeltaVector);
	const FRotator Lerped = UKismetMathLibrary::RLerp(Current, Desired, 0.1f, true);
	AllyCameraComponent->SetWorldRotation(Lerped, false, nullptr);
	const float TargetFOV = FOVMap->GetFloatValue(DeltaVector.Size());
	const float NewFOV = FMath::FInterpTo(AllyCameraComponent->FieldOfView, TargetFOV, DeltaTime, 3.0f);
	AllyCameraComponent->SetFieldOfView(NewFOV);
}

void APlayerController_BP_C::CanShowFader()
{
	// BP: menu GameState -> FaderWidget valid && !IsPlayingAnimation -> clear LeaveTestWeapon timer -> FaderWidgetShow()
	AGameStateBase* GS = UGameplayStatics::GetGameState(this);
	APBGameState_Menu_BP_C* AsMenu = Cast<APBGameState_Menu_BP_C>(GS);
	if (!AsMenu) return;
	if (IsValid(AsMenu->FaderWidget) && AsMenu->FaderWidget->IsPlayingAnimation()) return;
	if (UKismetSystemLibrary::K2_IsValidTimerHandle(LeaveTestWeaponTimerHandle))
	{
		UKismetSystemLibrary::K2_ClearAndInvalidateTimerHandle(this, LeaveTestWeaponTimerHandle);
	}
	AsMenu->FaderWidgetShow();
}

void APlayerController_BP_C::ClearScreenFX()
{
	// BP: IsLocalController -> owning PlayerCameraMgr_BP -> remove damage/armor-break screen modifiers
	if (!IsLocalController()) return;
	APlayerCameraManager* CM = UGameplayStatics::GetPlayerCameraManager(this, 0);
	APlayerCameraMgr_BP_C* AsMgr = Cast<APlayerCameraMgr_BP_C>(CM);
	if (AsMgr)
	{
		AsMgr->RemoveScreenDamageModifier();
		AsMgr->RemoveScreenArmorBreakModifier();
	}
}

void APlayerController_BP_C::DisableOutlineWithFocuseCharacter()
{
	// BP: bIsInDyingCameraState = false; BP_KillCamFocusTemp->Mesh->SetRenderCustomDepth(false)
	bIsInDyingCameraState = false;
	if (IsValid(BP_KillCamFocusTemp) && BP_KillCamFocusTemp->GetMesh())
	{
		BP_KillCamFocusTemp->GetMesh()->SetRenderCustomDepth(false);
	}
}

void APlayerController_BP_C::EnableOutlineWithFocuesCharacter()
{
	// BP: bIsInDyingCameraState = true; KillCamFocusActor cast PBCharacter -> cache + outline on
	bIsInDyingCameraState = true;
	if (!IsValid(KillCamFocusActor)) return;
	APBCharacter* AsPB = Cast<APBCharacter>(KillCamFocusActor);
	if (!AsPB) return;
	BP_KillCamFocusTemp = AsPB;
	if (AsPB->GetMesh()) AsPB->GetMesh()->SetRenderCustomDepth(true);
}

void APlayerController_BP_C::GetBattleMatchBoardClass(TSubclassOf<UUserWidget>& battleBoardClassOut)
{
	// BP: GameState cast PBGameState -> ModeInfo.ModeAliasName != "FFA" ? UMG_BattleBoard_InGame_Panel_C : BattleMatchBoard_FFA_V2_C
	AGameStateBase* GS = UGameplayStatics::GetGameState(this);
	APBGameState* AsPBGS = Cast<APBGameState>(GS);
	if (!AsPBGS) return;
	const FString Alias = AsPBGS->ModeInfo.ModeAliasName.ToString();
	if (!Alias.Equals(TEXT("FFA")))
	{
		battleBoardClassOut = UMG_BattleBoard_InGame_Panel_C::StaticClass();
	}
	else
	{
		battleBoardClassOut = UBattleMatchBoard_FFA_V2_C::StaticClass();
	}
}

void APlayerController_BP_C::GetKillCameraTargetPoint(FVector& TargetPoint)
{
	// BP: KillCamFocusActor cast PBCharacter -> Mesh socket "spine_03"; else KillCamFocusLocation
	TargetPoint = FVector::ZeroVector;
	if (!IsValid(KillCamFocusActor)) { TargetPoint = KillCamFocusLocation; return; }
	APBCharacter* AsPB = Cast<APBCharacter>(KillCamFocusActor);
	if (!AsPB) { TargetPoint = KillCamFocusLocation; return; }
	TargetPoint = AsPB->GetMesh() ? AsPB->GetMesh()->GetSocketLocation(FName(TEXT("spine_03"))) : KillCamFocusLocation;
}

void APlayerController_BP_C::GetVoxelBallBuildSpec(float HowFarInfront, float HowBig, FVector& LocationOut, FVector& DirectionOut, float& SizeOut)
{
	// BP: owning pawn cast PBCharacter_BP_C -> FirstPersonCameraComponent forward/pos ->
	// Location = pos + forward*HowFarInfront; Direction = forward; Size = HowBig
	APawn* Pwn = K2_GetPawn();
	if (!Pwn) return;
	APBCharacter_BP_C* AsBP = Cast<APBCharacter_BP_C>(Pwn);
	if (!AsBP || !AsBP->FirstPersonCameraComponent) return;
	const FVector Forward = AsBP->FirstPersonCameraComponent->GetForwardVector();
	const FVector CamPos = AsBP->FirstPersonCameraComponent->GetComponentLocation();
	LocationOut = CamPos + Forward * HowFarInfront;
	DirectionOut = Forward;
	SizeOut = HowBig;
}

bool APlayerController_BP_C::IsShowGameOption(bool& Result)
{
	// BP: IsValid(InGameOption) && InGameOption->IsInViewport()
	Result = IsValid(InGameOption) ? InGameOption->IsInViewport() : false;
	return Result;
}

void APlayerController_BP_C::IsGamePlaying(bool& Display)
{
	// BP: GameState cast PBGameState -> GetRemainingTime() != 0 -> IsDisplay = true; Display = IsDisplay
	IsDisplay = false;
	AGameStateBase* GS = UGameplayStatics::GetGameState(this);
	APBGameState* AsPBGS = Cast<APBGameState>(GS);
	if (AsPBGS && AsPBGS->RemainingTime != 0)
	{
		IsDisplay = true;
	}
	Display = IsDisplay;
}

void APlayerController_BP_C::ReadyLeaveTestWeapon()
{
	// BP: LeaveTestWeaponTimerHandle = K2_SetTimer(this, "LeaveTestWeaponLevel", 0.75, false)
	LeaveTestWeaponTimerHandle = UKismetSystemLibrary::K2_SetTimer(this, FString(TEXT("LeaveTestWeaponLevel")), 0.75f, false, 0.0f, 0.0f);
}

void APlayerController_BP_C::Reset_View_Target_on_Close_Option()
{
	// BP: pawn cast PBCharacter_BP_C -> IsInCharacterLifeStatus(1) && !bIsRescueLocked ->
	//     SetViewTarget(self); else SetViewTarget(pawn); no pawn -> SetViewTarget(self)
	APawn* Pwn = K2_GetPawn();
	if (!Pwn) { SetViewTargetWithBlend(this, 0.0f, EViewTargetBlendFunction::VTBlend_Linear, 0.0f, false); return; }
	APBCharacter_BP_C* AsBP = Cast<APBCharacter_BP_C>(Pwn);
	if (!AsBP) { SetViewTargetWithBlend(this, 0.0f, EViewTargetBlendFunction::VTBlend_Linear, 0.0f, false); return; }
	const bool bInLife = AsBP->IsInCharacterLifeStatus((EPBCharacterLifeStatus)1);
	const bool bNotRescueLocked = !AsBP->bIsRescueLocked;
	if (bInLife && bNotRescueLocked)
	{
		SetViewTargetWithBlend(this, 0.0f, EViewTargetBlendFunction::VTBlend_Linear, 0.0f, false);
	}
	else
	{
		SetViewTargetWithBlend(K2_GetPawn(), 0.0f, EViewTargetBlendFunction::VTBlend_Linear, 0.0f, false);
	}
}

static void PBAdjustSensitivity(UObject* WorldContext, const TCHAR* OptionName, float Delta, float Min, float Max, USetMouseInput_C* Widget, bool bADS)
{
	// shared by the four BP sensitivity functions: PBOptions Get/±/FClamp/Set + SaveOptions + widget refresh
	UPBOptions* Opt = (UPBOptions*)GEngine->GetEngineSubsystemBase(UPBOptions::StaticClass());
	if (!Opt) return;
	const float Current = Opt->GetFloatOption(FName(OptionName));
	const float Clamped = FMath::Clamp(Current + Delta, Min, Max);
	Opt->SetFloatOption(FName(OptionName), Clamped);
	Opt->SaveOptions();
	if (bADS) { if (Widget) Widget->SetADSSensitivity(); }
	else { if (Widget) Widget->SetCameraSensitivity(); }
	(void)WorldContext;
}

void APlayerController_BP_C::SetADSSensitivityDown() { PBAdjustSensitivity(this, TEXT("MouseADSSpeed"), -0.05f, 0.01f, 5.0f, SetMouseSensitivity, true); }
void APlayerController_BP_C::SetADSSensitivityUp()   { PBAdjustSensitivity(this, TEXT("MouseADSSpeed"), +0.05f, 0.01f, 5.0f, SetMouseSensitivity, true); }
void APlayerController_BP_C::SetCameraSensitivityDown(){ PBAdjustSensitivity(this, TEXT("MouseSpeed"), -0.1f, 0.01f, 10.0f, SetMouseSensitivity, false); }
void APlayerController_BP_C::SetCameraSensitivityUp()  { PBAdjustSensitivity(this, TEXT("MouseSpeed"), +0.1f, 0.01f, 10.0f, SetMouseSensitivity, false); }

void APlayerController_BP_C::Show_Scoreboard(bool NewShow)
{
	// BP: NewShow -> StopFlushingKeysWhenLostFocus(true) + ShowCursor + BattleMatchInfor viewport(layer2)
	//     else -> layer visibility back + BattleMatchInfor->RemoveFromParent
	if (NewShow)
	{
		UPBSoundManager::StopFlushingKeysWhenLostFocus(this, true);
		// ShowCursor() is an ubergraph-routed BP function (round 5)
		if (IsValid(BattleMatchInfor))
		{
			BattleMatchInfor->PBAddWidgetToViewport(EWidgetContainerType(2), 0);
			BattleMatchInfor->SetVisibility(ESlateVisibility::SelfHitTestInvisible); // SetVisibility(4)
			UPBGameViewportClient::SetLayerVisibility(this, this, EWidgetContainerType(2), ESlateVisibility::SelfHitTestInvisible);
		}
	}
	else
	{
		UPBGameViewportClient::SetLayerVisibility(this, this, EWidgetContainerType(2), ESlateVisibility::Collapsed); // SetLayerVisibility(...,1)
		if (IsValid(BattleMatchInfor))
		{
			BattleMatchInfor->RemoveFromParent();
		}
	}
}

void APlayerController_BP_C::ShowDisplayMap()
{
	// BP: GetStreamingLevel("UI_DispChar_Map")->SetShouldBeVisible(true); IsInTutorialLevel = false
	ULevelStreaming* Level = UGameplayStatics::GetStreamingLevel(this, FName(TEXT("UI_DispChar_Map")));
	if (Level) Level->SetShouldBeVisible(true);
	IsInTutorialLevel = false;
}

void APlayerController_BP_C::StartControlledPawnThridPersonCamera()
{
	// BP: UpdateControlledPawnThirdPersonCamera(); bFocusingControlledCharacter = true;
	//     character ChangeToSeeMesh(true); DeathCameraActor tick on + transform + FocusActor + view blend(0.3)
	UpdateControlledPawnThirdPersonCamera();
	bFocusingControlledCharacter = true;
	APBCharacter* PBChar = GetPBCharacter();
	if (!PBChar) return;
	APBCharacter_BP_C* AsBP = Cast<APBCharacter_BP_C>(PBChar);
	if (!AsBP) return;
	AsBP->ChangeToSeeMesh(true);
	if (!IsValid(DeathCameraActor)) return;
	DeathCameraActor->SetActorTickEnabled(true);
	DeathCameraActor->SetActorTransform(AsBP->GetTransform(), false, nullptr, ETeleportType::None);
	DeathCameraActor->FocusActor(AsBP);
	SetViewTargetWithBlend(DeathCameraActor, 0.3f, EViewTargetBlendFunction::VTBlend_Cubic, 0.0f, true);
}

void APlayerController_BP_C::StopControlledPawnThirdPersonCamera()
{
	// BP: bFocusingControlledCharacter = false; AllyCameraComponent reset (fixed transform, literals
	// elided in the draft - TODO(F-r5) exact pose from raw disasm)
	bFocusingControlledCharacter = false;
	if (AllyCameraComponent)
	{
		const FTransform ResetXform(FRotator::ZeroRotator, FVector::ZeroVector, FVector::OneVector);
		AllyCameraComponent->SetWorldTransform(ResetXform, false, nullptr, ETeleportType::None);
	}
}

void APlayerController_BP_C::UpdateControlledPawnThirdPersonCamera()
{
	// BP: bFocusingControlledCharacter && pawn -> cast PBCharacter -> Location = pawnPos + forward*(-300) ->
	//     FOV 105 -> SetWorldLocation(Location) -> aim from pawn forward vector
	if (!bFocusingControlledCharacter) return;
	APawn* Pwn = K2_GetPawn();
	if (!Pwn) return;
	APBCharacter* AsPB = Cast<APBCharacter>(Pwn);
	if (!AsPB) return;
	const FVector Location = AsPB->GetActorLocation() + AsPB->GetActorForwardVector() * -300.0f;
	if (!AllyCameraComponent) return;
	AllyCameraComponent->SetFieldOfView(105.0f);
	AllyCameraComponent->SetWorldLocation(Location);
	AllyCameraComponent->SetWorldRotation(PBForwardToRotator(AsPB->GetActorForwardVector()), false, nullptr);
}

void APlayerController_BP_C::LeaveTestWeaponLevel()
{
	// TODO(F-r5): ubergraph-routed in the BP; referenced by ReadyLeaveTestWeapon's K2_SetTimer.
	UE_LOG(LogPBRecompPCBP, Log, TEXT("LeaveTestWeaponLevel fired (ubergraph body pending round 5)"));
}

// ---- round 5 deferred bodies (ubergraph-routed flows; recovered bytecode on disk) ----

void APlayerController_BP_C::BP_NotifyStartKillCamera()
{
	// BP bytecode (flow-stack order):
	//   FOV 105 -> StopControlledPawnThirdPersonCamera -> KillCameraTargetPoint
	//   Dir = StartKillCamLocation - TargetPoint
	//   EndPoint = StartKillCamLocation + Normal(Dir, 0.0001)*500 + Up*120
	//   LineTraceSingle(self, Start, EndPoint, channel 1, false, [pawn], None, OutHit) -> hit ? EndPoint=Hit.Location
	//   K2_AttachToComponent(AllyCameraComponent, None, KeepRelative x3, true) -> SetWorldLocation(EndPoint)
	if (!AllyCameraComponent) return;
	AllyCameraComponent->SetFieldOfView(105.0f);
	StopControlledPawnThirdPersonCamera();
	FVector TargetPoint(ForceInit);
	GetKillCameraTargetPoint(TargetPoint);
	const FVector Dir = StartKillCamLocation - TargetPoint;
	FVector EndPoint = StartKillCamLocation + Dir.GetSafeNormal(0.0001f) * 500.0f + AllyCameraComponent->GetUpVector() * 120.0f;
	TArray<AActor*> IgnoreActors;
	IgnoreActors.Add(K2_GetPawn());
	FHitResult OutHit;
	const bool bHit = UKismetSystemLibrary::LineTraceSingle(this, StartKillCamLocation, EndPoint,
		ETraceTypeQuery(1), false, IgnoreActors, EDrawDebugTrace::None, OutHit, true);
	if (bHit) EndPoint = OutHit.Location;
	K2_AttachToComponent(AllyCameraComponent, NAME_None, EAttachmentRule::KeepRelative, EAttachmentRule::KeepRelative, EAttachmentRule::KeepRelative, true);
	AllyCameraComponent->SetWorldLocation(EndPoint, false, nullptr, ETeleportType::None);
}
void APlayerController_BP_C::BP_NotifyStartThreePersonCamera()
{
	// BP bytecode (flow-stack order):
	//   IsLocalPlayerController gate -> (KillCamFocusActor valid) FOV105 + SetRelativeRotation + SetViewTarget(self,0.3) +
	//   ChangeToSeeMesh(true) -> K2_AttachToComponent(SpringArmHitDownCamera) -> SetWorldLocation(StartTPCameraLocation) ->
	//   TargetPoint = spine_03 socket (char) or actor location -> aim -> Normal(dir)*500 + Up*120 -> LineTrace -> SetWorldLocation
	if (!IsLocalPlayerController()) return;
	if (IsValid(KillCamFocusActor))
	{
		if (AllyCameraComponent)
		{
			AllyCameraComponent->SetFieldOfView(105.0f);
			// BP K2_SetRelativeRotation(rot(...)): the literal rotator is elided in the k2cpp draft (TODO exact)
			AllyCameraComponent->SetRelativeRotation(FRotator::ZeroRotator, false, nullptr, ETeleportType::None);
		}
		bool Result = false;
		const bool bOptionShown = IsShowGameOption(Result);
		if (!bOptionShown) SetViewTargetWithBlend(this, 0.3f, EViewTargetBlendFunction::VTBlend_Cubic, 0.0f, false);
		APBCharacter* PBChar = GetPBCharacter();
		if (PBChar)
		{
			APBCharacter_BP_C* AsBP = Cast<APBCharacter_BP_C>(PBChar);
			if (AsBP) AsBP->ChangeToSeeMesh(true);
		}
	}
	APBCharacter_BP_C* AsBP2 = Cast<APBCharacter_BP_C>(K2_GetPawn());
	if (AsBP2 && AsBP2->SpringArmHitDownCamera)
	{
		AsBP2->K2_AttachToComponent(AsBP2->SpringArmHitDownCamera, NAME_None,
			EAttachmentRule::KeepRelative, EAttachmentRule::KeepRelative, EAttachmentRule::KeepRelative, true);
	}
	if (AllyCameraComponent) AllyCameraComponent->SetWorldLocation(StartTPCameraLocation, false, nullptr, ETeleportType::None);

	FVector TargetPoint(ForceInit);
	if (APBCharacter* FocusChar = Cast<APBCharacter>(KillCamFocusActor))
	{
		TargetPoint = (FocusChar->GetMesh() && FocusChar->GetMesh()->DoesSocketExist(FName(TEXT("spine_03"))))
			? FocusChar->GetMesh()->GetSocketLocation(FName(TEXT("spine_03")))
			: FocusChar->GetActorLocation();
	}
	else if (KillCamFocusActor)
	{
		TargetPoint = KillCamFocusActor->GetActorLocation();
	}
	if (AllyCameraComponent)
	{
		AllyCameraComponent->SetWorldRotation(PBForwardToRotator(TargetPoint - StartTPCameraLocation));
		const FVector Dir = StartTPCameraLocation - TargetPoint;
		FVector EndPoint = StartTPCameraLocation + Dir.GetSafeNormal(0.0001f) * 500.0f + AllyCameraComponent->GetUpVector() * 120.0f;
		TArray<AActor*> IgnoreActors;
		IgnoreActors.Add(K2_GetPawn());
		FHitResult OutHit;
		const bool bHit = UKismetSystemLibrary::LineTraceSingle(this, StartTPCameraLocation, EndPoint,
			ETraceTypeQuery(0), false, IgnoreActors, EDrawDebugTrace::None, OutHit, true);
		if (bHit) EndPoint = OutHit.Location;
		AllyCameraComponent->SetWorldLocation(EndPoint, false, nullptr, ETeleportType::None);
	}
}
void APlayerController_BP_C::SetInputValue()
{
	// BP SetInputValue (bytecode-verified): 7 axis reads into the BP members.
	// (BP stub has no parameter copies -> no-arg signature.)
	const float MoveUp = GetInputAxisValue(FName(TEXT("MoveUp")));
	const float MoveForward = GetInputAxisValue(FName(TEXT("MoveForward")));
	const float MoveRight = GetInputAxisValue(FName(TEXT("MoveRight")));
	LocalInputVector = FVector(MoveForward, MoveUp, MoveRight); // MakeVector(Forward, Up, Right)
	MouseX = GetInputAxisKeyValue(FKey(FName(TEXT("MouseX"))));
	MouseY = GetInputAxisKeyValue(FKey(FName(TEXT("MouseY"))));
	LookUpRate = GetInputAxisValue(FName(TEXT("LookUpRate")));
	TurnRate = GetInputAxisValue(FName(TEXT("TurnRate")));
}

void APlayerController_BP_C::BackMainWidget()
{
	// BP BackMainWidget (bytecode-verified): GameAndUI input mode -> CSTMWidget valid?
	// BackLastFocus + SetVisibility(0) + ToShow + bShowMouseCursor=true + CSTMWidget=null -> PrintString
	UWidgetBlueprintLibrary::SetInputMode_GameAndUIEx(this, nullptr, EMouseLockMode::DoNotLock, true);
	if (IsValid(CSTMWidget))
	{
		CSTMWidget->BackLastFocus();
		CSTMWidget->SetVisibility(ESlateVisibility::Visible);
		CSTMWidget->ToShow();
		bShowMouseCursor = true;
		CSTMWidget = nullptr;
	}
	UE_LOG(LogPBRecompPCBP, Log, TEXT("BackMainWidget"));
}
void APlayerController_BP_C::ShowCursor() { ExecuteUbergraph_PlayerController_BP(7423); }
void APlayerController_BP_C::EventOnMatchEnd() { ExecuteUbergraph_PlayerController_BP(5190); }
void APlayerController_BP_C::Event_CheckInput() { ExecuteUbergraph_PlayerController_BP(6336); }
void APlayerController_BP_C::K2_BeginRoleSelection() { ExecuteUbergraph_PlayerController_BP(4626); }
void APlayerController_BP_C::K2_CloseScoreBoardForKeyboard() { ExecuteUbergraph_PlayerController_BP(7298); }
void APlayerController_BP_C::K2_ControllerClientRestart() { ExecuteUbergraph_PlayerController_BP(7601); }
void APlayerController_BP_C::K2_EndRoleSelection() { ExecuteUbergraph_PlayerController_BP(4627); }
void APlayerController_BP_C::K2_EnterObserverState() { ExecuteUbergraph_PlayerController_BP(7530); }
void APlayerController_BP_C::K2_ExitObserverState() { ExecuteUbergraph_PlayerController_BP(7535); }
void APlayerController_BP_C::K2_NotifyBeKilled(APBPlayerState* KillerPlayerState, APBPlayerState* KilledPlayerState, UObject* KillerDamageType, EPBHitZone HitZone, UObject* InInstigatorRenderTarget, UObject* InInstigatorTexture)
{
	K2Node_Event_KillerPlayerState = KillerPlayerState;
	(void)KilledPlayerState; (void)KillerDamageType; (void)HitZone; (void)InInstigatorRenderTarget; (void)InInstigatorTexture;
	ExecuteUbergraph_PlayerController_BP(7095);
}
void APlayerController_BP_C::K2_OnMVPShowStart_Experiment() { ExecuteUbergraph_PlayerController_BP(4720); }
void APlayerController_BP_C::K2_OnMVPShowStop_Experiment() { ExecuteUbergraph_PlayerController_BP(5907); }
void APlayerController_BP_C::K2_OpenExitTutorial() { ExecuteUbergraph_PlayerController_BP(7513); }
void APlayerController_BP_C::K2_OpenFeedback() { ExecuteUbergraph_PlayerController_BP(7476); }
void APlayerController_BP_C::K2_OpenInGameSelectRole() { ExecuteUbergraph_PlayerController_BP(7335); }
void APlayerController_BP_C::K2_PawnReplicatedPossess() { ExecuteUbergraph_PlayerController_BP(7600); }
void APlayerController_BP_C::K2_PawnReplicatedUnpossess() { ExecuteUbergraph_PlayerController_BP(7460); }
void APlayerController_BP_C::K2_PressedScoreBoard() { ExecuteUbergraph_PlayerController_BP(7293); }
void APlayerController_BP_C::K2_StartThirdPersonCamera() { ExecuteUbergraph_PlayerController_BP(7450); }
void APlayerController_BP_C::K2_StopThirdPersonCamera() { ExecuteUbergraph_PlayerController_BP(7455); }
void APlayerController_BP_C::LaunchFreeCam() { ExecuteUbergraph_PlayerController_BP(2819); }
void APlayerController_BP_C::NotifyClearInterface() { ExecuteUbergraph_PlayerController_BP(5534); }
void APlayerController_BP_C::NotifyEndWarmUp() { ExecuteUbergraph_PlayerController_BP(5895); }
void APlayerController_BP_C::NotifyFirstTimeInGame() { ExecuteUbergraph_PlayerController_BP(5602); }
void APlayerController_BP_C::NotifyOnConfirmMessageShowUp(const FConfirmInfo& info)
{
	K2Node_Event_info = info;
	ExecuteUbergraph_PlayerController_BP(6624);
}
void APlayerController_BP_C::NotifyStartKillCamera() { ExecuteUbergraph_PlayerController_BP(7340); }
void APlayerController_BP_C::NotifyStartWarmUp() { ExecuteUbergraph_PlayerController_BP(5894); }
void APlayerController_BP_C::NotifyStopKillCamera() { ExecuteUbergraph_PlayerController_BP(7355); }
void APlayerController_BP_C::NotifyUpdateKillCamera(float DeltaTime)
{
	K2Node_Event_DeltaTime = DeltaTime;
	ExecuteUbergraph_PlayerController_BP(7384);
}
void APlayerController_BP_C::OnConfirmFromUI(bool bYes)
{
	K2Node_CustomEvent_bYes = bYes;
	ExecuteUbergraph_PlayerController_BP(7075);
}
void APlayerController_BP_C::OnScoreBoardDestruct() { ExecuteUbergraph_PlayerController_BP(7518); }
void APlayerController_BP_C::HandleConfirmLeaveGAME() {}
void APlayerController_BP_C::HandleVoxel(bool bAdd, const FVector& Location, const FVector& Direction, float Size)
{
	// BP HandleVoxel (recovered prefix): GetAllActorsOfClass(world) -> Array_IsValidIndex(0) -> guard.
	// The recovered body stops after the validity check (TODO(F-r5): the tail was not recovered);
	// the call-site params are recorded for the smoke evidence.
	(void)Location; (void)Direction; (void)Size;
	TArray<AActor*> AllActors;
	UGameplayStatics::GetAllActorsOfClass(this, AActor::StaticClass(), AllActors);
	if (AllActors.IsValidIndex(0))
	{
		++GPBRecompPCHandleVoxelCalls;
		GPBRecompPCHandleVoxelLastAdd = bAdd;
	}
}
void APlayerController_BP_C::SendVoxelEditHistory() {}
void APlayerController_BP_C::ShowSelectWeaponWidget() { ExecuteUbergraph_PlayerController_BP(5912); }
void APlayerController_BP_C::SwitchPossessMultiCast(bool ToFreeCam)
{
	K2Node_CustomEvent_ToFreeCam = ToFreeCam;
	ExecuteUbergraph_PlayerController_BP(3429);
}
void APlayerController_BP_C::VoxelReady() {}
void APlayerController_BP_C::CheckVoxelReady() {}
void APlayerController_BP_C::BlockedUserInGAME() {}
void APlayerController_BP_C::PossessOn() {}
void APlayerController_BP_C::LeaveTutorialLevel() {}
void APlayerController_BP_C::BP_UpdateThreePersonCamera() {}

// ---- round 6 routing functions (ubergraph entries; two are wired with strongly-mapped blocks) ----

void APlayerController_BP_C::CloseOptionMenu() { ExecuteUbergraph_PlayerController_BP(5741); }
void APlayerController_BP_C::InpActEvt_AddAimSensitivity_K2Node_InputActionEvent() { ExecuteUbergraph_PlayerController_BP(7638); }
void APlayerController_BP_C::InpActEvt_ReduceAimSensitivity_K2Node_InputActionEvent() { ExecuteUbergraph_PlayerController_BP(7481); }
void APlayerController_BP_C::InpActEvt_U_K2Node_InputKeyEvent() { ExecuteUbergraph_PlayerController_BP(5933); }
void APlayerController_BP_C::InpActEvt_Y_K2Node_InputKeyEvent() { ExecuteUbergraph_PlayerController_BP(6230); }
void APlayerController_BP_C::ServerHasInput() { ExecuteUbergraph_PlayerController_BP(6312); }
void APlayerController_BP_C::ServerHaveNoInput() { ExecuteUbergraph_PlayerController_BP(6324); }
void APlayerController_BP_C::ServerVoxelReady() { ExecuteUbergraph_PlayerController_BP(7475); }

void APlayerController_BP_C::InpActEvt_AddCameraSensitivity_K2Node_InputActionEvent()
{
	ExecuteUbergraph_PlayerController_BP(3595);
}

void APlayerController_BP_C::InpActEvt_ReduceCameraSensitivity_K2Node_InputActionEvent()
{
	ExecuteUbergraph_PlayerController_BP(922);
}

void APlayerController_BP_C::BeginPlay()
{
	Super::BeginPlay();
	// BP ReceiveBeginPlay -> ExecuteUbergraph(4830)
	ExecuteUbergraph_PlayerController_BP(4830);
}

void APlayerController_BP_C::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	// BP ReceiveEndPlay -> ExecuteUbergraph(4725)
	ExecuteUbergraph_PlayerController_BP(4725);
}

void APlayerController_BP_C::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// BP ReceiveTick -> ExecuteUbergraph(6235)
	ExecuteUbergraph_PlayerController_BP(6235);
}

void APlayerController_BP_C::TeardownDeathCameraActor()
{
	// BP ubergraph [2419..2595]: IsValid -> K2_DestroyActor; IsValid -> SetActorTickEnabled(false)
	// + K2_DetachFromActor(KeepWorld x3) + K2_SetActorLocation(vec literal elided -> zero, no sweep)
	if (IsValid(DeathCameraActor))
	{
		DeathCameraActor->K2_DestroyActor();
	}
	if (IsValid(DeathCameraActor))
	{
		DeathCameraActor->SetActorTickEnabled(false);
		DeathCameraActor->K2_DetachFromActor(EDetachmentRule::KeepWorld, EDetachmentRule::KeepWorld, EDetachmentRule::KeepWorld);
		FHitResult SweepHitResult;
		DeathCameraActor->K2_SetActorLocation(FVector::ZeroVector, false, SweepHitResult, false);
	}
}

void APlayerController_BP_C::BeginPlaySetup()
{
	// BP ubergraph [4812..5162]: bind EventOnMatchEnd to OnMatchEnd; IsLocalController x2 gates:
	// spawn BP_CameraActorDeath_C at identity transform; create the SetMouseInput sensitivity widget.
	FScriptDelegate MatchEndDelegate;
	MatchEndDelegate.BindUFunction(this, FName(TEXT("EventOnMatchEnd")));
	OnMatchEnd.AddUnique(MatchEndDelegate);
	if (IsLocalController())
	{
		const FTransform SpawnXform = FTransform::Identity;
		AActor* Spawned = UGameplayStatics::BeginDeferredActorSpawnFromClass(
			this, ABP_CameraActorDeath_C::StaticClass(), SpawnXform, ESpawnActorCollisionHandlingMethod(0), this);
		if (Spawned)
		{
			DeathCameraActor = Cast<ABP_CameraActorDeath_C>(UGameplayStatics::FinishSpawningActor(Spawned, SpawnXform));
		}
		SetMouseSensitivity = Cast<USetMouseInput_C>(
			UWidgetBlueprintLibrary::Create(this, USetMouseInput_C::StaticClass(), nullptr)); // BP passes nullptr owner
	}
}

void APlayerController_BP_C::CreateAndShowBattleMatchBoard()
{
	// BP ubergraph [1629..1869]: GetBattleMatchBoardClass -> Create -> BattleMatchInfor ->
	// (dyncast UMG_BattleBoard_InGame_Panel_C + OnDestructEvent bind elided: the panel port has no
	// OnDestructEvent surface) -> Show_Scoreboard(true). Null-class guard for headless runs.
	TSubclassOf<UUserWidget> BoardClass = nullptr;
	GetBattleMatchBoardClass(BoardClass);
	if (!BoardClass)
	{
		return;
	}
	BattleMatchInfor = Cast<UPBUserWidget>(UWidgetBlueprintLibrary::Create(this, BoardClass, this));
	Show_Scoreboard(true);
}

void APlayerController_BP_C::ExecuteUbergraph_PlayerController_BP(int32 EntryPoint)
{
	// Round 6: two entries with strong semantic/block evidence are transcribed; the remaining
	// 44 entries stay TODO(F-r7) (the 411-statement ubergraph is read and noted in
	// docs/k2/pc-uppergraph-notes.md; entry PC vs statement offsets drift irregularly, so
	// entries must be aligned by semantic block, not by switch-on-PC).
	switch (EntryPoint)
	{
	case 922: // InpActEvt_ReduceCameraSensitivity (button released)
		UKismetSystemLibrary::K2_ClearTimer(this, FString(TEXT("SetCameraSensitivityDown")));
	{
		bool Display = false;
		IsGamePlaying(Display);
		if (Display)
		{
			SetCameraSensitivityDown();
			// BP: Delay(self, 0.5) latent -> immediate continuation (documented approximation)
		}
		break;
	}
	case 3595: // InpActEvt_AddCameraSensitivity (button released)
		UKismetSystemLibrary::K2_ClearTimer(this, FString(TEXT("SetCameraSensitivityUp")));
		break;
	// ---- round 10: kill-camera / third-person cluster (ubergraph blocks [7300]..[7395]) ----
	case 7340: // NotifyStartKillCamera -> [7300] EnableOutlineWithFocuesCharacter()
		EnableOutlineWithFocuesCharacter();
		break;
	case 7355: // NotifyStopKillCamera -> [7315] BP_NotifyStopKillCamera(); DisableOutlineWithFocuseCharacter()
		BP_NotifyStopKillCamera();
		DisableOutlineWithFocuseCharacter();
		break;
	case 7455: // K2_StopThirdPersonCamera -> [7368] BP_NotifyStopThreePersonCamera()
		BP_NotifyStopThreePersonCamera();
		break;
	case 7384: // NotifyUpdateKillCamera(DeltaTime) -> [7344] BP_UpdateKillCamera(DeltaTime)
		BP_UpdateKillCamera(K2Node_Event_DeltaTime);
		break;
	case 7450: // K2_StartThirdPersonCamera -> [7395] StartControlledPawnThridPersonCamera()
		StartControlledPawnThridPersonCamera();
		break;
	case 7423: // ShowCursor (block [7383]: bShowMouseCursor := true)
		bShowMouseCursor = true;
		break;
	// ---- round 13: tick / clear-interface entries ----
	case 6235: // ReceiveTick -> [6195..6271] if IsLocalController: SetInputValue; Event_CheckInput; UpdateControlledPawnThirdPersonCamera
		if (IsLocalController())
		{
			SetInputValue();
			Event_CheckInput();
			UpdateControlledPawnThirdPersonCamera();
		}
		break;
	case 5534: // NotifyClearInterface -> [5502..5569] GetPlayerController(0)->SetCinematicMode(false,false,false,true,true)
		if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
		{
			PC->SetCinematicMode(false, false, false, true, true);
		}
		break;
	// ---- round 14: warm-up / first-time-in-game / close-option-menu entries ----
	case 5602: // NotifyFirstTimeInGame -> [5570..5708] bWaitToStart=true; IsValid/IsInViewport gates -> RemoveFromParent
		bWaitToStart = true;
		if (!IsValid(FinalBattleBoard)) break;
		if (!FinalBattleBoard->IsInViewport()) break;
		FinalBattleBoard->RemoveFromParent();
		break;
	case 5741: // CloseOptionMenu (entry-32=[5709]) -> [5709..5728] CloseWideget.Broadcast()
		CloseWideget.Broadcast();
		++GPBRecompPCCloseOptionCalls;
		break;
	case 5894: // NotifyStartWarmUp (entry-32=[5862] popexec) -> empty flow (immediate return)
		break;
	case 5895: // NotifyEndWarmUp (entry-32=[5863]) -> [5863..5874] bWarmupEnd := true
		bWarmupEnd = true;
		break;
	// ---- round 17: aim-sensitivity input action releases (key var evidence: Key_4/Key_6) ----
	case 7481: // InpActEvt_ReduceAimSensitivity -> [7441] Key_4 -> jump 6081 -> [6041] K2_ClearTimer("SetADSSensitivityDown")
		++GPBRecompPCAimSensClearDownCalls;
		UKismetSystemLibrary::K2_ClearTimer(this, FString(TEXT("SetADSSensitivityDown")));
		break;
	case 7638: // InpActEvt_AddAimSensitivity -> [7598] Key_6 -> jump 5993 -> [5957] K2_ClearTimer("SetADSSensitivityUp")
		++GPBRecompPCAimSensClearUpCalls;
		UKismetSystemLibrary::K2_ClearTimer(this, FString(TEXT("SetADSSensitivityUp")));
		break;
	// ---- round 19: shift-model aligned entries (5907/5912/7298/7335) ----
	case 5907: // K2_OnMVPShowStop_Experiment -> [5875] jump 5761 -> (5761-32=[5729]) GetPawn->Cast->ChangeToSeeMesh(false)
		if (APBCharacter_BP_C* AsChar = Cast<APBCharacter_BP_C>(K2_GetPawn()))
		{
			AsChar->ChangeToSeeMesh(false);
		}
		break;
	case 5912: // ShowSelectWeaponWidget -> [5880] push 5922; jump 5602 -> [5570] firsttime flow; pop -> [5890] SetNormalNavigationConfig
		bWaitToStart = true;
		if (IsValid(FinalBattleBoard) && FinalBattleBoard->IsInViewport())
		{
			FinalBattleBoard->RemoveFromParent();
		}
		SetNormalNavigationConfig();
		break;
	case 7298: // K2_CloseScoreBoardForKeyboard -> [1973..2084]: device==Keyboard -> jump 1116 -> [1096] hide BattleMatchInfor
	{
		UPBOptions* Opt = (UPBOptions*)GEngine->GetEngineSubsystemBase(UPBOptions::StaticClass());
		if (!Opt) break;
		if (Opt->GetCurrentActivateInputDevice(false) == EInputDevice::Keyboard)
		{
			if (IsValid(BattleMatchInfor) && BattleMatchInfor->IsVisible())
			{
				BattleMatchInfor->RemoveFromParent();
			}
		}
		break;
	}
	case 7335: // K2_OpenInGameSelectRole -> [1901] GetLocalPlayerSubsystem(PBMainMenuManager)->PushInGameMenu(InGameOption_V2_C)
	{
		UPBMainMenuManager* Mgr = Cast<UPBMainMenuManager>(
			USubsystemBlueprintLibrary::GetLocalPlayerSubsystem(this, UPBMainMenuManager::StaticClass()));
		if (Mgr)
		{
			Mgr->PushInGameMenu(UInGameOption_V2_C::StaticClass());
		}
		break;
	}
	// ---- round 20: replicated-possess / voxel-ready / client-restart teardown (entry-40 model) ----
	case 7460: // K2_PawnReplicatedUnpossess -> [7420] ClearScreenFX()
		ClearScreenFX();
		break;
	case 7475: // ServerVoxelReady -> [7435] popexec -> empty flow (immediate return)
		break;
	case 7600: // K2_PawnReplicatedPossess -> [7560] popexec -> empty flow (immediate return)
		break;
	case 7601: // K2_ControllerClientRestart -> [7561] jump 2439 -> [2419..2595] DeathCameraActor teardown -> [15] ClearScreenFX
		TeardownDeathCameraActor();
		ClearScreenFX();
		break;
	// ---- round 16: input-state flag setters ----
	case 6312: // ServerHasInput -> [6272..6283] HasInput := true
		HasInput = true;
		break;
	case 6324: // ServerHaveNoInput -> [6284..6295] HasInput := false
		HasInput = false;
		break;
	// ---- round 21: lifecycle / match-end / input-key / kill / scoreboard entries (the last 11) ----
	case 4626: // K2_BeginRoleSelection -> [4620..4631] init flag; jump 4295 -> [4281] SetMouseSensitivity = Create(SetMouseInput_C)
	case 4627: // K2_EndRoleSelection   -> same block (entries 1 byte apart; low-confidence mapping, documented)
		SetMouseSensitivity = Cast<USetMouseInput_C>(
			UWidgetBlueprintLibrary::Create(this, USetMouseInput_C::StaticClass(), nullptr)); // BP passes nullptr owner
		break;
	case 4720: // K2_OnMVPShowStart_Experiment -> [4702..4797] hide board + ClearScreenFX + teardown; pop -> [4812] beginplay setup
		if (IsValid(BattleMatchInfor))
		{
			BattleMatchInfor->RemoveFromParent();
		}
		ClearScreenFX();
		TeardownDeathCameraActor();
		BeginPlaySetup();
		break;
	case 4725: // ReceiveEndPlay -> [4707..4797] hide BattleMatchInfor -> ClearScreenFX -> jump 2363 -> DeathCamera teardown
		if (IsValid(BattleMatchInfor))
		{
			BattleMatchInfor->RemoveFromParent();
		}
		ClearScreenFX();
		TeardownDeathCameraActor();
		break;
	case 4830: // ReceiveBeginPlay -> [4812..5162] bind OnMatchEnd; local -> spawn DeathCameraActor + SetMouseInput widget
		BeginPlaySetup();
		break;
	case 5190: // EventOnMatchEnd -> [5186..5569] match-end sequence
		if (UPBUserWidget* DeathWidget = GetOnDeathWidget())
		{
			DeathWidget->RemoveFromParent();
		}
		if (IsValid(BattleMatchInfor))
		{
			BattleMatchInfor->SetVisibility(ESlateVisibility::Hidden); // byte 2 = Hidden
		}
		SaveGameData();
		// BP: Delay(self, 0.05) latent -> immediate continuation (documented approximation)
		UnBindGameInputComponetKey();
		bWaitToStart = false;
		bWarmupEnd = false;
		if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
		{
			PC->SetCinematicMode(false, false, false, true, true);
		}
		break;
	case 5933: // InpActEvt_U -> [5901] jump 4099 -> [4071..4168] GetVoxelBallBuildSpec + HandleVoxel(true)
	{
		FVector VoxelLoc(ForceInit), VoxelDir(ForceInit);
		float VoxelSpecSize = 0.0f;
		GetVoxelBallBuildSpec(VoxelSize, 100.0f, VoxelLoc, VoxelDir, VoxelSpecSize);
		HandleVoxel(true, VoxelLoc, VoxelDir, VoxelSpecSize);
		break;
	}
	case 6230: // InpActEvt_Y -> [6190] jump 4197 -> [4169..4266] GetVoxelBallBuildSpec + HandleVoxel(false)
	{
		FVector VoxelLoc(ForceInit), VoxelDir(ForceInit);
		float VoxelSpecSize = 0.0f;
		GetVoxelBallBuildSpec(VoxelSize, 100.0f, VoxelLoc, VoxelDir, VoxelSpecSize);
		HandleVoxel(false, VoxelLoc, VoxelDir, VoxelSpecSize);
		break;
	}
	case 6336: // Event_CheckInput -> [6296..6579] HasInput <-> VSize(LocalInputVector) state machine
	{
		const float InputSize = LocalInputVector.Size();
		if (!HasInput && InputSize > 0.2f)
		{
			// [6440] -> jump 4628 -> [4620] init -> [4662..4673] HasInput = true; ServerHasInput()
			HasInput = true;
			ServerHasInput();
		}
		else if (HasInput && InputSize <= 0.2f)
		{
			// [6526] -> [3697..3755] HasInput = false; ServerHaveNoInput(); hide SetMouseSensitivity
			HasInput = false;
			ServerHaveNoInput();
			if (IsValid(SetMouseSensitivity))
			{
				SetMouseSensitivity->RemoveFromParent();
			}
		}
		break;
	}
	case 7095: // K2_NotifyBeKilled -> [7055..7252] killer validation chain; the recovered block has no further action
		if (IsValid(K2Node_Event_KillerPlayerState) && IsValid(K2Node_Event_KillerPlayerState->GetPawn()))
		{
			if (Cast<APBCharacter_BP_C>(K2Node_Event_KillerPlayerState->GetPawn()))
			{
				// BP: both cast paths just end this flow (popexec at [7252])
			}
		}
		break;
	case 7293: // K2_PressedScoreBoard -> [7253] jump 1244 -> [1224..1900] scoreboard create/show flow
	{
		UPBOptions* Opt = (UPBOptions*)GEngine->GetEngineSubsystemBase(UPBOptions::StaticClass());
		if (!Opt) break;
		const EInputDevice Device = Opt->GetCurrentActivateInputDevice(false);
		if (Device != EInputDevice::Keyboard)
		{
			// gamepad devices (1..5) -> [1901] PushInGameMenu(InGameOption_V2_C)
			if (UPBMainMenuManager* Mgr = Cast<UPBMainMenuManager>(
				USubsystemBlueprintLibrary::GetLocalPlayerSubsystem(this, UPBMainMenuManager::StaticClass())))
			{
				Mgr->PushInGameMenu(UInGameOption_V2_C::StaticClass());
			}
			break;
		}
		if (IsValid(BattleMatchInfor))
		{
			if (BattleMatchInfor->IsVisible())
			{
				CreateAndShowBattleMatchBoard(); // visible + keyboard -> refresh with a fresh board ([1629..1869])
			}
			else
			{
				Show_Scoreboard(false);          // [1885]
			}
		}
		else
		{
			CreateAndShowBattleMatchBoard();     // [1629..1869]
		}
		break;
	}
	// ---- round 15: LaunchFreeCam (free-cam possess toggle) ----
	case 2819: // LaunchFreeCam -> [2791..3400]: PBCharacter pawn? -> spawn/possess FreeCamChar : FreeCamChar pawn -> Possess Original
	{
		if (APBCharacter_BP_C* AsChar = Cast<APBCharacter_BP_C>(K2_GetPawn()))
		{
			OriginalPlayerCharacter = AsChar;
			if (!IsValid(FreeCamChar))
			{
				const FTransform Tr = AsChar->GetTransform();
				AActor* Spawned = UGameplayStatics::BeginDeferredActorSpawnFromClass(
					this, AFreeCamChar_C::StaticClass(), Tr, ESpawnActorCollisionHandlingMethod(2), this);
				if (Spawned)
				{
					FreeCamChar = Cast<AFreeCamChar_C>(UGameplayStatics::FinishSpawningActor(Spawned, Tr));
				}
			}
			if (IsValid(FreeCamChar))
			{
				Possess(FreeCamChar);
			}
		}
		else if (AFreeCamChar_C* AsFree = Cast<AFreeCamChar_C>(K2_GetPawn()))
		{
			if (IsValid(OriginalPlayerCharacter))
			{
				Possess(OriginalPlayerCharacter);
			}
		}
		break;
	}
	// ---- round 11: feedback / observer / scoreboard cluster (tail blocks [7436]..[7559] and their jump targets) ----
	case 7476: // K2_OpenFeedback -> [7436] jump 2119 -> [2099..2170] PushInGameMenu(UMG_FeedbackWidget_C)
	{
		UPBMainMenuManager_BP_C* Mgr = Cast<UPBMainMenuManager_BP_C>(
			USubsystemBlueprintLibrary::GetLocalPlayerSubsystem(this, UPBMainMenuManager_BP_C::StaticClass()));
		if (Mgr)
		{
			Mgr->PushInGameMenu(UUMG_FeedbackWidget_C::StaticClass());
		}
		break;
	}
	case 7513: // K2_OpenExitTutorial -> [7473] jump 2191 -> [2171..2233] PBPromptManager::ExitTutorialPopUp()
	{
		UPBPromptManager* Prompt = Cast<UPBPromptManager>(
			USubsystemBlueprintLibrary::GetLocalPlayerSubsystem(this, UPBPromptManager::StaticClass()));
		if (Prompt)
		{
			Prompt->ExitTutorialPopUp();
		}
		break;
	}
	case 7518: // OnScoreBoardDestruct -> [7478] bShowScoreboard := false
		bShowScoreboard = false;
		break;
	case 7530: // K2_EnterObserverState -> [7490] jump 2254 -> [2234..2342] sound "ObserveNoise" + ClearScreenFX
		UFL_PlaySoundFunction_C::TriggerEventInGameSoundAttached(
			FName(TEXT("ObserveNoise")), FName(TEXT("Observe")), GetRootComponent(),
			EAttachLocation::SnapToTarget, this);
		ClearScreenFX();
		break;
	case 7535: // K2_ExitObserverState -> [7495..7559] stop "Observe" sound group + ClearScreenFX
		UFL_PlaySoundFunction_C::StopInGameSoundByEventGroup(FName(TEXT("Observe")), this);
		ClearScreenFX();
		break;
	// ---- round 12: confirm-page / free-cam multicast cluster ----
	case 3429: // SwitchPossessMultiCast(ToFreeCam) -> [3401] if ToFreeCam -> EnteringFreeCam else LeavingFreeCam
		if (K2Node_CustomEvent_ToFreeCam)
		{
			if (IsValid(FreeCamChar)) FreeCamChar->EnteringFreeCam();
		}
		else
		{
			if (IsValid(FreeCamChar)) FreeCamChar->LeavingFreeCam();
		}
		break;
	case 6624: // NotifyOnConfirmMessageShowUp(info) -> [6594..7034]: ensure ConfirmPage -> viewport -> bind + Set_Info
	{
		const FConfirmInfo& Info = K2Node_Event_info;
		if (!IsValid(ConfirmPage))
		{
			UUserWidget* Created = UWidgetBlueprintLibrary::Create(
				this, UCard_ConfirmPage_C::StaticClass(), UGameplayStatics::GetPlayerController(this, 0));
			ConfirmPage = Cast<UCard_ConfirmPage_C>(Created);
		}
		if (!ConfirmPage) break;
		if (!ConfirmPage->IsInViewport())
		{
			ConfirmPage->AddToViewport(0);
		}
		FScriptDelegate ConfirmDelegate;
		ConfirmDelegate.BindUFunction(this, FName(TEXT("OnConfirmFromUI")));
		ConfirmPage->Set_Info(Info.Title, Info.Description, Info.ConfirmButtonText, Info.CancleButtonText,
			Info.bOnlyYesButton, Info.bBackgroundToNo, Info.bShouldHanleFocus, ConfirmDelegate);
		break;
	}
	case 7075: // OnConfirmFromUI(bYes) -> [7035] OnConfirm(bYes)
		OnConfirm(K2Node_CustomEvent_bYes);
		break;
	default:
		break;
	}
}

