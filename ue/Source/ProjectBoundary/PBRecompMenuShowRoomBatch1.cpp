// bp-a r41 (round41): Menu/ShowRoom batch 1 implementations (see PBRecompMenuShowRoomBatch1.h).
// Sources: RE/out/bp-a_work/offs2/conv_PBPlayerController_Menu_BP_C.txt,
//          conv_BP_PBShowRoomCameraActor_ShowRoom_C.txt, conv_PBGameStateMenu_BP_C.txt.
#include "PBRecompMenuShowRoomBatch1.h"

#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Blueprint/WidgetTree.h"
#include "Camera/CameraComponent.h"
#include "Components/TimelineComponent.h"
#include "Engine/DataTable.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/DataTableFunctionLibrary.h"
#include "PBRecompBlackFader.h"
#include "PBRecompCardConfirmPage.h"

// =============================================================================================
// APBPlayerController_Menu_BP_C (parent APBPlayerController_Menu; 1 BP function: ReceiveBeginPlay).
// ubergraph: entry 52 -> Delay(0.2s, resume@15) -> SetInputMode_UIOnlyEx(this, nullptr, LockAlways=2).
// Delay latent: same documented immediate-continuation approximation as PBRecompPlayerControllerBP.cpp
// (the SetInputMode call itself is Slate-touching -> IsRunningCommandlet guard per the 21fbf5 precedent).
// =============================================================================================
void APBPlayerController_Menu_BP_C::BeginPlay()
{
	Super::BeginPlay();
	ExecuteUbergraph_PBPlayerController_Menu_BP(52);
}

void APBPlayerController_Menu_BP_C::ExecuteUbergraph_PBPlayerController_Menu_BP(int32 EntryPoint)
{
	(void)EntryPoint;
	// L_15 (Delay resume point): UWidgetBlueprintLibrary::SetInputMode_UIOnlyEx(this, nullptr, 2)
	if (!IsRunningCommandlet())
	{
		UWidgetBlueprintLibrary::SetInputMode_UIOnlyEx(this, nullptr, EMouseLockMode::LockAlways);
	}
	// 51: PopExecutionFlow -> pushed 107 (return)
}

// =============================================================================================
// ABP_PBShowRoomCameraActor_ShowRoom_C (parent APBShowRoomCameraActor; 4 BP functions).
// ubergraph (25 stmts): Tick(723)->StartRoll roll; SetCameraMode(713)->timeline PlayFromStart;
// Timeline update(10)->CamPosUpdateAlpha + DT row lerp (rotation / FOV / aperture); finished(718)->ret.
// =============================================================================================
void ABP_PBShowRoomCameraActor_ShowRoom_C::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	(void)DeltaSeconds;
	ExecuteUbergraph_BP_PBShowRoomCameraActor_ShowRoom(723);
}

void ABP_PBShowRoomCameraActor_ShowRoom_C::K2_SetCameraMode(FName NewCamMode)
{
	K2Node_Event_NewCamMode = NewCamMode;
	ExecuteUbergraph_BP_PBShowRoomCameraActor_ShowRoom(713);
}

void ABP_PBShowRoomCameraActor_ShowRoom_C::Timeline_0__UpdateFunc()
{
	ExecuteUbergraph_BP_PBShowRoomCameraActor_ShowRoom(10);
}

void ABP_PBShowRoomCameraActor_ShowRoom_C::Timeline_0__FinishedFunc()
{
	ExecuteUbergraph_BP_PBShowRoomCameraActor_ShowRoom(718);
}

void ABP_PBShowRoomCameraActor_ShowRoom_C::ExecuteUbergraph_BP_PBShowRoomCameraActor_ShowRoom(int32 EntryPoint)
{
	// BP locals
	bool CallFunc_GetDataTableRowFromName_ReturnValue = false;
	FShowRoomCamDataRow CallFunc_GetDataTableRowFromName_OutRow;
	FRotator CallFunc_K2_GetActorRotation_ReturnValue = FRotator::ZeroRotator;
	FRotator CallFunc_RLerp_ReturnValue = FRotator::ZeroRotator;
	float CallFunc_Lerp_ReturnValue = 0.0f;
	float CallFunc_Lerp_ReturnValue_2 = 0.0f;

	int32 FlowPC = EntryPoint;
	goto Dispatch;

Dispatch:
	switch (FlowPC)
	{
	case 10: goto L_10;
	case 601:
	case 723: goto L_601;      // Tick entry 723 ~= region start 601 (k2conv pc rounding)
	case 676:
	case 713: goto L_676;      // SetCameraMode entry 713
	case 718: return;          // 718: timeline finished -> goto L_728 (return)
	case 728:
	default: return;
	}

L_10:
	// 10: CamPosUpdateAlpha = Timeline_0_Reset_3D3CB732... (BP timeline float-track getter). The
	// cooked port has no timeline asset -> keep the stored alpha (documented approximation: the
	// engine call returns the timeline's float track value; GetPlaybackPosition is the closest
	// C++ surface on UTimelineComponent).
	if (Timeline_0)
	{
		CamPosUpdateAlpha = Timeline_0->GetPlaybackPosition();
	}
	// 37: GetDataTableRowFromName(DT_ShowRoomCamDataTable, K2Node_Event_NewCamMode, OutRow).
	// The FTableRowBase& BP overload is a check(0) stub in the engine (BP reflection thunk only) ->
	// native callers use the Generic_ void* entry (null-safe, exactly what the thunk calls).
	CallFunc_GetDataTableRowFromName_ReturnValue = UDataTableFunctionLibrary::Generic_GetDataTableRowFromName(
		DT_ShowRoomCamDataTable, K2Node_Event_NewCamMode, &CallFunc_GetDataTableRowFromName_OutRow);
	// 106: if (!found) -> L_728
	if (!CallFunc_GetDataTableRowFromName_ReturnValue) return;
	{
		// 120-213: rotation = RLerp(GetActorRotation, Row.CamRotation, Alpha, true); SetActorRotation
		CallFunc_K2_GetActorRotation_ReturnValue = K2_GetActorRotation();
		CallFunc_RLerp_ReturnValue = UKismetMathLibrary::RLerp(
			CallFunc_K2_GetActorRotation_ReturnValue,
			CallFunc_GetDataTableRowFromName_OutRow.CamRotation,
			CamPosUpdateAlpha, true);
		K2_SetActorRotation(CallFunc_RLerp_ReturnValue, false);
		// 243-356: CurrentFOV = Lerp(CameraComponent->FieldOfView, Row.CamFOV, Alpha); SetFieldOfView
		// (CameraComponent is the engine ACameraActor's private AllowPrivateAccess member -> the BP
		// graph sees it via AllowPrivateAccess; the C++ port reads it through GetCameraComponent().)
		if (UCameraComponent* CamComp = GetCameraComponent())
		{
			CallFunc_Lerp_ReturnValue = UKismetMathLibrary::Lerp(
				CamComp->FieldOfView,
				CallFunc_GetDataTableRowFromName_OutRow.CamFOV,
				CamPosUpdateAlpha);
			CurrentFOV = CallFunc_Lerp_ReturnValue;
			CamComp->SetFieldOfView(CurrentFOV);
			// 401-554: aperture lerp + override flag
			CallFunc_Lerp_ReturnValue_2 = UKismetMathLibrary::Lerp(
				CamComp->PostProcessSettings.DepthOfFieldFstop,
				CallFunc_GetDataTableRowFromName_OutRow.CamAperture,
				CamPosUpdateAlpha);
			CamComp->PostProcessSettings.DepthOfFieldFstop = CallFunc_Lerp_ReturnValue_2;
			CamComp->PostProcessSettings.bOverride_DepthOfFieldFstop = true;
		}
	}
	// 596: goto L_728
	return;

L_601:
	// 601: if (!StartRoll) -> L_728
	if (!StartRoll) return;
	{
		// 615: SpringArmComponent->K2_AddWorldRotation(rot(...), false, SweepHitResult, false).
		// The conv draft elides the literal rot(...) constants (k2conv elision; TODO(bp): re-decode
		// from the uexp import literals). Zero delta keeps the branch shape as a documented no-op
		// until the constant is recovered. The ported base stores the spring arm as UObject*.
		if (USpringArmComponent* SpringArm = Cast<USpringArmComponent>(SpringArmComponent))
		{
			SpringArm->K2_AddWorldRotation(FRotator(0.0f, 0.0f, 0.0f), false, CallFunc_K2_AddWorldRotation_SweepHitResult, false);
		}
	}
	// 671: goto L_728
	return;

L_676:
	// 676: Timeline_1->PlayFromStart() (guard: no timeline sub-object in the cooked port)
	if (Timeline_1)
	{
		Timeline_1->PlayFromStart();
	}
	// 708: goto L_728
	return;
}

// =============================================================================================
// APBGameStateMenu_BP_C (parent APBGameState_Menu; 4 BP functions, 2 empty bodies).
// =============================================================================================
UBlackFader_C* APBGameStateMenu_BP_C::CreateFaderWidget()
{
	UBlackFader_C* CallFunc_Create_ReturnValue = nullptr;
	{
		APlayerController* CallFunc_GetPlayerController_ReturnValue = UGameplayStatics::GetPlayerController(this, 0);
		UUserWidget* Created = UWidgetBlueprintLibrary::Create(this, UBlackFader_C::StaticClass(), CallFunc_GetPlayerController_ReturnValue);
		CallFunc_Create_ReturnValue = Cast<UBlackFader_C>(Created);
		// 87: FaderWidget = created
		FaderWidget = CallFunc_Create_ReturnValue;
		// 106: FaderWidget->PBAddWidgetToViewport(5, 0)   (container 5 = Loading)
		if (FaderWidget)
		{
			FaderWidget->PBAddWidgetToViewport(static_cast<EWidgetContainerType>(5), 0);
		}
	}
	// 149: ReturnValue = created
	return CallFunc_Create_ReturnValue;
}

void APBGameStateMenu_BP_C::FaderWidgetShow()
{
	// 0: IsValid(FaderWidget)
	if (!IsValid(FaderWidget))
	{
		// L_104: CreateFaderWidget() -> 128: created->Fade(1.0f) -> 169 (Clear)
		UBlackFader_C* CallFunc_CreateFaderWidget_ReturnValue = CreateFaderWidget();
		if (CallFunc_CreateFaderWidget_ReturnValue)
		{
			CallFunc_CreateFaderWidget_ReturnValue->Fade(1.0f);
		}
	}
	else
	{
		// 43: IsPlayingAnimation; 85: if (playing) -> L_252 (keep the running fade)
		if (FaderWidget->IsPlayingAnimation())
		{
			return;
		}
		// L_206: Fade(1.0f)
		FaderWidget->Fade(1.0f);
	}
	// L_169: FaderWidget->FadeOutShowDispatcher.Clear()
	if (FaderWidget)
	{
		FaderWidget->FadeOutShowDispatcher.Empty();   // BP Array_Clear node == TArray::Empty()
	}
	// L_252: return
}

void APBGameStateMenu_BP_C::ExitShootingRangeSettingPage()
{
	// BP body: return
}

void APBGameStateMenu_BP_C::EnterTestFieldDelegate__DelegateSignature()
{
	// BP body: return (delegate signature stub)
}
