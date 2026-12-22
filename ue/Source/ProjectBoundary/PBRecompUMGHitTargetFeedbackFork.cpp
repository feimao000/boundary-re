// F deep-water port of BP class UMG_InGameUI_HitTargetFeedbackFork_C (K2 bytecode restored).
#include "PBRecompUMGHitTargetFeedbackFork.h"
#include "Misc/CoreMisc.h"   // IsRunningCommandlet (port: no Slate renderer in commandlet)
#include "PBRecompFLPlaySoundFunction.h"
#include "PBRecompGES.h"
#include "PBRecompSettingDeps.h"

#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "Components/MeshComponent.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Slate/SlateBrushAsset.h"
#include "Blueprint/SlateBlueprintLibrary.h"
#include "TimerManager.h"

void UUMG_InGameUI_HitTargetFeedbackFork_C::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	// BP 1222: owning PC -> bind OnClientInstigatedAnyDamage_Event -> register gameplay listeners (397)
	APlayerController* PC = GetOwningPlayer();
	APBPlayerController* AsPB = Cast<APBPlayerController>(PC);
	if (AsPB)
	{
		FScriptDelegate Delegate;
		Delegate.BindUFunction(this, FName(TEXT("OnClientInstigatedAnyDamage_Event")));
		AsPB->OnClientInstigatedAnyDamage.Add(Delegate);
	}
	ExecuteUbergraph_UMG_InGameUI_HitTargetFeedbackFork(397);
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::NativeConstruct()
{
	Super::NativeConstruct();
	// 同一实例移除后再挂回，NativeOnInitialized 不会再次执行。
	ExecuteUbergraph_UMG_InGameUI_HitTargetFeedbackFork(397);
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::CancelGameplayListeners()
{
	if (IsValid(KillEnemyListener)) KillEnemyListener->Cancel();
	if (IsValid(ArmorDestroyListener)) ArmorDestroyListener->Cancel();
	KillEnemyListener = nullptr;
	ArmorDestroyListener = nullptr;
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::NativeDestruct()
{
	CancelGameplayListeners();
	Super::NativeDestruct();
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	K2Node_Event_MyGeometry = MyGeometry;
	K2Node_Event_InDeltaTime = InDeltaTime;
	ExecuteUbergraph_UMG_InGameUI_HitTargetFeedbackFork(859);
}

// ---- damage entry points ----

void UUMG_InGameUI_HitTargetFeedbackFork_C::OnClientInstigatedAnyDamage_Event(const FPBEventAttackDetailInfo& AttachInfo)
{
	K2Node_CustomEvent_AttachInfo = AttachInfo;
	ExecuteUbergraph_UMG_InGameUI_HitTargetFeedbackFork(1390);
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::HitTargetHandle(float Damage, bool KillShot, bool HeadShot, bool ArmorShot)
{
	// BP: UpdateHitDamageTemp(Damage);
	//     KillShot?  KillEnemy + PlaySoundFXOnHitEnemy(1) + 0.3s ClientKillSound timer
	//     HitEnemy() + HeadShot? PlaySoundFXOnHitEnemy(2)
	//     ArmorShot? HitArmot()
	//     else PlaySoundFXOnHitEnemy(0)
	UpdateHitDamageTemp(Damage);
	if (KillShot)
	{
		KillEnemy();
		UNormalFunctionLibrary_C::PlaySoundFXOnHitEnemy((EPBHitZone)1, this);
		FTimerDynamicDelegate TimerD;
		TimerD.BindUFunction(this, FName(TEXT("ClientKillSound")));
		UKismetSystemLibrary::K2_SetTimerDelegate(TimerD, 0.3f, false, 0.0f, 0.0f);
		return;
	}
	HitEnemy();
	if (HeadShot)
	{
		UNormalFunctionLibrary_C::PlaySoundFXOnHitEnemy((EPBHitZone)2, this);
		return;
	}
	if (ArmorShot)
	{
		HitArmot();
		return;
	}
	UNormalFunctionLibrary_C::PlaySoundFXOnHitEnemy((EPBHitZone)0, this);
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::Hit_Target_Handle(const FPBEventAttackDetailInfo& AttackInfo)
{
	// BP: victim cast chain: PBCharacter -> HitEnemy + damage + sound (+ SpawnKillLock when air tightness over max);
	//     PBVehicle -> HitArmot; PBShieldHover -> HitArmot
	APBCharacter* AsCharacter = Cast<APBCharacter>(AttackInfo.VictimObject);
	if (AsCharacter)
	{
		HitEnemy();
		UpdateHitDamageTemp(AttackInfo.Damage);
		UNormalFunctionLibrary_C::PlaySoundFXOnHitEnemy(AttackInfo.HitZone, this);
		const float MaxAir = AsCharacter->GetMaxAirTightness();
		const float Air = AsCharacter->GetAirTightness();
		if (Air > MaxAir)
		{
			PlayAnimation(SpawnKillLock, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, false);
		}
		return;
	}
	APBVehicle* AsVehicle = Cast<APBVehicle>(AttackInfo.VictimObject);
	if (AsVehicle)
	{
		HitArmot();
		return;
	}
	APBShieldHover* AsShield = Cast<APBShieldHover>(AttackInfo.VictimObject);
	if (AsShield)
	{
		HitArmot();
	}
}

// ---- visual branches ----

void UUMG_InGameUI_HitTargetFeedbackFork_C::HitEnemy()
{
	// uber 1115: PlayHitEnemyAnim()
	PlayHitEnemyAnim();
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::PlayHitEnemyAnim()
{
	if (AnimHitFeedback) PlayAnimation(AnimHitFeedback, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, false);
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::HitArmot()
{
	// uber 1135: PlayAnimation(AnimHitFeedback_Armor) + PlaySoundFXOnHitEnemy(13, self)
	if (AnimHitFeedback_Armor) PlayAnimation(AnimHitFeedback_Armor, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, false);
	UNormalFunctionLibrary_C::PlaySoundFXOnHitEnemy((EPBHitZone)13, this);
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::KillEnemy()
{
	// uber 1130 -> jump 30: FOCKMID texture = FockTextures[2]; StopFeedBackAnimation; PlayAnimation(AnimKillColorTrans)
	if (FOCKMID && FockTextures.IsValidIndex(2))
	{
		FOCKMID->SetTextureParameterValue(FName(TEXT("Texture")), FockTextures[2]);
	}
	StopFeedBackAnimation();
	if (AnimKillColorTrans) PlayAnimation(AnimKillColorTrans, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, false);
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::ArmorDestoryHandle()
{
	HitArmot();
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::StopFeedBackAnimation()
{
	// BP: if (IsAnimationPlaying(AnimHitFeedback)) StopAnimation(AnimHitFeedback)
	if (AnimHitFeedback && IsAnimationPlaying(AnimHitFeedback))
	{
		StopAnimation(AnimHitFeedback);
	}
}

// ---- material / damage feedback ----

void UUMG_InGameUI_HitTargetFeedbackFork_C::UpdateHitDamageTemp(float InDamage)
{
	CurrentDamage = InDamage * 0.01f;
	UpdateHitForkMaterialSize();
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::UpdateHitForkMaterialSize()
{
	// BP: if (!IsValid(FOCKMID)) FOCKMID = CreateDynamicMaterialInstance(this, MAT_UI_HUD_Hitfeedback_Inst);
	//     then HitFeedback->SetBrushFromMaterial(FOCKMID); SetTexByDamage(CurrentDamage)
	if (!FOCKMID)
	{
		if (MAT_UI_HUD_Hitfeedback_Inst)
		{
			FOCKMID = UMaterialInstanceDynamic::Create(MAT_UI_HUD_Hitfeedback_Inst, this, FName(TEXT("None")));
		}
		if (!FOCKMID) return;
	}
	if (HitFeedback && FOCKMID && !IsRunningCommandlet()) HitFeedback->SetBrushFromMaterial(FOCKMID);   // FOCKMID can be null headless
	SetTexByDamage(CurrentDamage);
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::SetTexByDamage(float InDamage)
{
	// BP: 0<InDamage<0.5 -> FockTextures[0]; 0.5<InDamage<1.0 -> [1]; InDamage>1.0 -> [1]
	if (!FOCKMID) return;
	if (InDamage > 0.0f && InDamage < 0.5f)
	{
		if (FockTextures.IsValidIndex(0)) FOCKMID->SetTextureParameterValue(FName(TEXT("Texture")), FockTextures[0]);
	}
	else if (InDamage > 0.5f && InDamage < 1.0f)
	{
		if (FockTextures.IsValidIndex(1)) FOCKMID->SetTextureParameterValue(FName(TEXT("Texture")), FockTextures[1]);
	}
	else if (InDamage > 1.0f)
	{
		if (FockTextures.IsValidIndex(1)) FOCKMID->SetTextureParameterValue(FName(TEXT("Texture")), FockTextures[1]);
	}
}

// ---- sight-mesh tracking ----

void UUMG_InGameUI_HitTargetFeedbackFork_C::FindSightMesh()
{
	// BP: owning pawn dyncast PBCharacter_BP_C (port: APBCharacter) -> CurrentWeapon ->
	//     WP_GSW_LP/MSP class equality -> Sight1PMesh = null; else part-slot map slot 6 -> GetPartMesh1P()
	// (weapon part system is placeholder in this port: GetWeaponSlotPartMap returns an empty map,
	//  so Sight1PMesh stays null and UpdateLocation keeps the fallback translation - documented)
	APBCharacter* Pawn = Cast<APBCharacter>(GetOwningPlayerPawn());
	if (!Pawn) return;
	CurrentPawn = Pawn;
	APBWeapon* Weapon = Pawn->GetCurrentWeapon();
	if (!Weapon) return;
	UClass* WClass = Weapon->GetClass();
	if (WClass == WP_GSW_LP_C || WClass == WP_GSW_MSP_C)
	{
		Sight1PMesh = nullptr;
		return;
	}
	UPBWeaponPartManager* PartMgr = Weapon->GetWeaponPartMgr();
	if (!PartMgr) return;
	const TMap<EPBPartSlotType, UPartDataHolderComponent*> SlotMap = PartMgr->GetWeaponSlotPartMap(Weapon);
	UPartDataHolderComponent* const* Found = SlotMap.Find((EPBPartSlotType)6);
	if (!Found || !*Found) return;
	UMeshComponent* PartMesh = (*Found)->GetPartMesh1P();
	if (PartMesh == Sight1PMesh) return;
	Sight1PMesh = PartMesh;
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::UpdateLocation(const FGeometry& Geometry)
{
	// BP: Sight1PMesh valid -> world "FrontSight" socket -> screen pos -> widget local ->
	//     lerp by GetAimingRatio -> HitArmorImage/HitFeedback SetRenderTranslation;
	//     else both translations reset to zero
	FVector2D Translation(0.0f, 0.0f);
	if (Sight1PMesh)
	{
		const FVector2D AbsoluteSize = USlateBlueprintLibrary::GetAbsoluteSize(Geometry);
		const FVector2D HalfNeg = AbsoluteSize * -0.5f;
		const FVector SocketLoc = Sight1PMesh->GetSocketLocation(FName(TEXT("FrontSight")));
		FVector2D ScreenPosition(0.0f, 0.0f);
		UBlueprintFunctions::GetScreenPositionFromWorldLocation(this, SocketLoc, ScreenPosition);
		FVector2D Local(0.0f, 0.0f);
		USlateBlueprintLibrary::ScreenToWidgetLocal(this, Geometry, ScreenPosition + HalfNeg, Local);
		const float AimingRatio = CurrentPawn ? CurrentPawn->GetAimingRatio() : 0.0f;
		Translation = FVector2D(FMath::Lerp(0.0f, Local.X, AimingRatio), FMath::Lerp(0.0f, Local.Y, AimingRatio));
	}
	if (HitArmorImage) HitArmorImage->SetRenderTranslation(Translation);
	if (HitFeedback) HitFeedback->SetRenderTranslation(Translation);
}

// ---- 本地界面事件 ----

void UUMG_InGameUI_HitTargetFeedbackFork_C::ClientKilltagertHandle(const FPBEventAttackDetailInfo& AttackInfo)
{
	// BP: KillEnemy + PlaySoundFXOnHitEnemy(AttackInfo.HitZone) + 0.3s ClientKillSound timer
	KillEnemy();
	UNormalFunctionLibrary_C::PlaySoundFXOnHitEnemy(AttackInfo.HitZone, this);
	FTimerDynamicDelegate TimerD;
	TimerD.BindUFunction(this, FName(TEXT("ClientKillSound")));
	UKismetSystemLibrary::K2_SetTimerDelegate(TimerD, 0.3f, false, 0.0f, 0.0f);
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::ClientKillSound()
{
	// BP: FL_PlaySoundFunction.Trigger_Event_Character_Sound_2D("KillEnemy", self)
	UFL_PlaySoundFunction_C::Trigger_Event_Character_Sound_2D(FName(TEXT("KillEnemy")), this);
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::OnMessageReceived_KillEnemy(UObject* ProxyObject)
{
	if (ProxyObject != KillEnemyListener || !IsValid(KillEnemyListener)) return;
	ExecuteUbergraph_UMG_InGameUI_HitTargetFeedbackFork(240);
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::OnMessageReceived_ArmorDestroy(UObject* ProxyObject)
{
	if (ProxyObject != ArmorDestroyListener || !IsValid(ArmorDestroyListener)) return;
	APlayerController* PC = GetOwningPlayer();
	if (!IsValid(PC) || !PC->IsLocalController()) return;
	ExecuteUbergraph_UMG_InGameUI_HitTargetFeedbackFork(15);
}

void UUMG_InGameUI_HitTargetFeedbackFork_C::ExecuteUbergraph_UMG_InGameUI_HitTargetFeedbackFork(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 15:
		ArmorDestoryHandle();
		break;
	case 240:
	{
		APlayerController* PC = GetOwningPlayer();
		if (!IsValid(PC) || !PC->IsLocalController() || !IsValid(KillEnemyListener)) break;
		FPBGameplayEventParam_CharacterKillEnemy Payload{};
		if (!KillEnemyListener->GetPayload(Payload)) break;
		const FPBEventAttackDetailInfo& Attack = Payload.AttackInfo;
		if (Attack.InstigatorController && Attack.InstigatorController != PC) break;
		if (Attack.InstigatorPlayerState && Attack.InstigatorPlayerState != PC->PlayerState) break;
		ClientKilltagertHandle(Attack);
		break;
	}
	case 397:
	{
		APlayerController* PC = GetOwningPlayer();
		if (!IsValid(PC) || !PC->IsLocalController())
		{
			CancelGameplayListeners();
			break;
		}
		auto BindLocal = [this](UGESAsyncAction_ListenForGameplayEvent*& Listener, const TCHAR* Tag, FName Handler)
		{
			if (IsValid(Listener) && Listener->IsActive()) return;
			Listener = UGESAsyncAction_ListenForGameplayEvent::ListenForGameplayEvent(
				this, PBRecompGESTag(Tag), true, false, false, nullptr, 0.f, -1, EGESEventMatch::ExactMatch);
			if (!Listener) return;
			FScriptDelegate Delegate;
			Delegate.BindUFunction(this, Handler);
			Listener->OnMessageReceived.Add(Delegate);
			Listener->Activate();
		};
		BindLocal(KillEnemyListener, TEXT("Event.Character.KillEnemy"),
			GET_FUNCTION_NAME_CHECKED(UUMG_InGameUI_HitTargetFeedbackFork_C, OnMessageReceived_KillEnemy));
		BindLocal(ArmorDestroyListener, TEXT("Event.Character.ArmorDestroy"),
			GET_FUNCTION_NAME_CHECKED(UUMG_InGameUI_HitTargetFeedbackFork_C, OnMessageReceived_ArmorDestroy));
		break;
	}
	case 859:
	{
		// Tick body: if any hit/kill anim playing -> FindSightMesh + UpdateLocation + PlayHitEnemyAnim
		const bool bHitPlaying = AnimHitFeedback && IsAnimationPlaying(AnimHitFeedback);
		const bool bArmorPlaying = AnimHitFeedback_Armor && IsAnimationPlaying(AnimHitFeedback_Armor);
		const bool bKillPlaying = AnimKillColorTrans && IsAnimationPlaying(AnimKillColorTrans);
		if (bHitPlaying || bArmorPlaying || bKillPlaying)
		{
			FindSightMesh();
			if (CurrentPawn) UpdateLocation(K2Node_Event_MyGeometry);
			PlayHitEnemyAnim();
		}
		break;
	}
	case 1115:
		HitEnemy();
		break;
	case 1130:
		KillEnemy();
		break;
	case 1135:
		HitArmot();
		break;
	case 1222:
	case 1390:
		Hit_Target_Handle(K2Node_CustomEvent_AttachInfo);
		break;
	default:
		break;
	}
}
