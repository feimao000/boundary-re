// PBRecompNearDeathChain.cpp -- round43 (match-study P0, knockdown_chain.md / port_queue.md):
//   P0-1 character life-state machine (ZeroHealth -> KnockedDown/Dead -> GES + client notify),
//   P0-2 replication payload alignment (FPBBeDisabledInfo 48B / FPBZeroHealthInfo 40B) + OnRep bodies,
//   P0-4 QuickRespawn face (Enable/Disable/Allow/Is/GetPercent/GetRemainTime),
//   P0-5 respawn loop (ServerQuickRespawn -> ClientRestartAtStartSpot -> ClientReadyAtStartSpot).
// Evidence: OnRep_BeDisabledInfo 0x15BAA30 (25B), OnRep_PlayerLifeStatus 0x1679090, OnRep_NumDeaths
// 0x1678E00, EnableQuickRespawn 0x15ACDD0 (117B), AllowQuickRespawn 0x15A2080 (188B),
// GetEnableQuickRespawnPercent 0x15AFD80 (174B), GetEnableQuickRespawnRemainTime 0x15AFE30 (56B),
// sdk_schema offsets (ZeroHealthInfo @0xDD8 / CharacterLifeStatus @0x20E0 / NumDeaths @0x354 /
// LastUpdatedPlayerLifeStatus @0x3D0 / BeDisabledInfo @0x1F8 sz48) and the 12-16 night crash archive.
#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "PBRecompGES.h"

// ---- record counters (smoke selftest reads these) ----
int32 GPBRecompNearDeath_KnockedDownGES = 0;
int32 GPBRecompNearDeath_KilledGES = 0;
int32 GPBRecompNearDeath_ClientBeKnockedDown = 0;
int32 GPBRecompNearDeath_ClientBeKilled = 0;
int32 GPBRecompNearDeath_ClientRestartAtStartSpot = 0;
int32 GPBRecompNearDeath_ClientReadyAtStartSpot = 0;
int32 GPBRecompNearDeath_EnableQuickRespawn = 0;
int32 GPBRecompNearDeath_DisableQuickRespawn = 0;
int32 GPBRecompNearDeath_ArmorDispatch = 0;
int32 GPBRecompNearDeath_OnRepZeroHealthInfo = 0;
int32 GPBRecompNearDeath_OnRepPlayerLifeStatus = 0;
int32 GPBRecompNearDeath_OnRepNumDeaths = 0;

// fixture (defined in PBRecompPBGameStateTutorialsBP.cpp; smoke sets/restores it)
extern FPBModeRuleSetting GPBRecompModeRuleSettingFixture;
extern bool GPBRecompModeRuleSettingFixtureSet;

// Same rule-source route as PBGetModeRuleSettingState (PBCoreRecompGameStateBP.cpp):
// fixture first (smoke), then AuthGameMode -> APBGameMode::GetModeRuleSetting(), default otherwise.
static FPBModeRuleSetting PBResolveModeRuleForQuickRespawn(const APlayerController* PC)
{
	if (GPBRecompModeRuleSettingFixtureSet)
	{
		return GPBRecompModeRuleSettingFixture;
	}
	const UWorld* W = PC ? PC->GetWorld() : nullptr;
	if (W)
	{
		if (const APBGameMode* GM = Cast<APBGameMode>(W->GetAuthGameMode()))
		{
			return GM->GetModeRuleSetting();
		}
	}
	return FPBModeRuleSetting{};
}

// ================= APBCharacter: life-state machine (P0-1) =================

void APBCharacter::ZeroHealth(const FDamageEvent& DamageEvent, APawn* PawnInstigator, AActor* DamageCauser, EPBHitZone HitZone, float BeKilledImpulseFromAmmo)
{
	// PORT ADAPTATION: original native bodies (damage settle -> armor -> life status) are mode-coupled
	// with no UFUNCTION thunk to anchor on. Reconstructed contract:
	//   record ZeroHealthInfo (schema Net+RepNotify payload @0xDD8) -> advance CharacterLifeStatus
	//   (@0x20E0) Alive->KnockedDown (or ->Dead when already down) -> BP hook -> client RPC ->
	//   GES broadcast (native broadcast point, high-confidence inference: knockdown_chain 1.3).
	const EPBCharacterLifeStatus NewStatus = (CharacterLifeStatus == EPBCharacterLifeStatus::Alive)
		? EPBCharacterLifeStatus::KnockedDown
		: EPBCharacterLifeStatus::Dead;
	ZeroHealthInfo = FPBZeroHealthInfo{};
	ZeroHealthInfo.ActorInstigator = PawnInstigator;
	ZeroHealthInfo.DamageEvent = DamageEvent;
	ZeroHealthInfo.HitZone = HitZone;
	ZeroHealthInfo.BeKilledImpulseFromAmmo = BeKilledImpulseFromAmmo;
	ZeroHealthInfo.ChangedCharacterLifeStatus = NewStatus;
	CharacterLifeStatus = NewStatus;

	if (NewStatus == EPBCharacterLifeStatus::KnockedDown)
	{
		NotifyZeroHealth();
		ClientBeKnockedDown(ZeroHealthInfo);
		FPBGameplayEventParam_CharacterBeDisabled PD;
		PD.BeDisabledCharacter = this;
		++GPBRecompNearDeath_KnockedDownGES;
		UGESEventManager::BroadcastGameplayEventPayload(this, PBRecompGESTag(TEXT("Event.Character.KnockedDown")), EGESEventRole::Server, PD);
	}
}

void APBCharacter::BeKilled(const FDamageEvent& DamageEvent, APawn* PawnInstigator, EPBHitZone HitZone, float BeKilledImpulseFromAmmo)
{
	// Dead leg of the chain: 12-16 client_msg_trace (DS -> ClientBeKilled, then
	// BroadcastDeathOfTheWholeCamp / OnRep_ZeroHealthInfo / OnRep_NumDeaths appear together).
	ZeroHealthInfo = FPBZeroHealthInfo{};
	ZeroHealthInfo.ActorInstigator = PawnInstigator;
	ZeroHealthInfo.DamageEvent = DamageEvent;
	ZeroHealthInfo.HitZone = HitZone;
	ZeroHealthInfo.BeKilledImpulseFromAmmo = BeKilledImpulseFromAmmo;
	ZeroHealthInfo.ChangedCharacterLifeStatus = EPBCharacterLifeStatus::Dead;
	CharacterLifeStatus = EPBCharacterLifeStatus::Dead;
	if (PBPlayerState)
	{
		++PBPlayerState->NumDeaths;   // schema APBPlayerState.NumDeaths @0x354
	}
	NotifyBeKilled();
	ClientBeKilled(ZeroHealthInfo);
	FPBGameplayEventParam_CharacterBeKilled PK;
	PK.BeKilledCharacter = this;
	++GPBRecompNearDeath_KilledGES;
	UGESEventManager::BroadcastGameplayEventPayload(this, PBRecompGESTag(TEXT("Event.Character.Killed")), EGESEventRole::Server, PK);
}

void APBCharacter::ClientBeKnockedDown(const FPBZeroHealthInfo& Info)
{
	// Client RPC shape (thunks 0x183C540/0x1840A00 -> layered net machinery; body unrecovered).
	// BOUNDARY: the dying HUD/camera consumers (C3 PlayerHUD / C4 widgets / C8 camera mgr) are not
	// ported; the client-side effect is the status mirror + record.
	++GPBRecompNearDeath_ClientBeKnockedDown;
	CharacterLifeStatus = Info.ChangedCharacterLifeStatus;
}

void APBCharacter::ClientBeKilled(const FPBZeroHealthInfo& Info)
{
	// Client RPC shape (thunks 0x183C510/0x1840930). BOUNDARY: KillCam / PlayerHUD.NotifyBeKilled
	// consumers (C3/C5) are not ported; record + mirror only.
	++GPBRecompNearDeath_ClientBeKilled;
	CharacterLifeStatus = Info.ChangedCharacterLifeStatus;
}

void APBCharacter::NotifyZeroHealth()
{
	// virtual BP hook (PBCharacter_BP_C.NotifyZeroHealth); native APBCharacter default: none.
}

void APBCharacter::NotifyBeKilled()
{
	// virtual BP hook (PBCharacter_BP_C.NotifyBeKilled); native APBCharacter default: none.
}

void APBCharacter::OnRep_ZeroHealthInfo()
{
	// RepNotify shape: thunk 0x17BCDF0 resolves through the param-frame layer (helper 0x1BDF2F0);
	// the tail body is not separable. PORT: mirror the replicated status, record.
	++GPBRecompNearDeath_OnRepZeroHealthInfo;
	CharacterLifeStatus = ZeroHealthInfo.ChangedCharacterLifeStatus;
}

void APBCharacter::ClientReadyAtStartSpot(APBTeamStart* StartSpot)
{
	// respawn loop P0-5 (thunk 0x1841860): client confirms readiness at the restarted start spot.
	++GPBRecompNearDeath_ClientReadyAtStartSpot;
	bReadyInStartSpot = true;              // schema @0x1F41
	LastRestartedStartSpot = StartSpot;    // schema @0x1F48
}

void APBCharacter::ServerReadyAtStartSpot(APBTeamStart* StartSpot)
{
	// thunk 0x1843890 -> 0x1A94F20 (server confirm). PORT: same state on the authority copy.
	++GPBRecompNearDeath_ClientReadyAtStartSpot;
	bReadyInStartSpot = true;
	LastRestartedStartSpot = StartSpot;
}

// ================= APBPlayerController: QuickRespawn face (P0-4) + loop (P0-5) =================

bool APBPlayerController::AllowQuickRespawn()
{
	// native 0x15A2080 (188B): mode phase-list machinery (phase obj @GameState+0x120, phase index vs
	// list, rule bool @mode+0x3b8, pawn-null branch @0x5B0, virtual @0x760). PORT keeps the observable
	// contract: mode rule bAllowQuickRespawn && this controller's pawn is knocked down.
	if (!PBCharacter)
	{
		return false;
	}
	const FPBModeRuleSetting Rule = PBResolveModeRuleForQuickRespawn(this);
	return Rule.bAllowQuickRespawn && PBCharacter->IsInCharacterLifeStatus(EPBCharacterLifeStatus::KnockedDown);
}

void APBPlayerController::EnableQuickRespawn()
{
	// native 0x15ACDD0 (117B): gate = AllowQuickRespawn() && !(enabled bit @0x690 & 1); then arms the
	// QuickRespawn timer (handle @0x680) with the mode cooldown and notifies the HUD (K2_StartQuickRespawn
	// -> PlayerHUD_BP_C: C3 not recompiled, record-only here). PORT arms world-seconds fields with
	// identical Percent/RemainTime math to 0x15AFD80/0x15AFE30 (remaining/total clamped to 0..1).
	if (bQuickRespawnEnabled || !AllowQuickRespawn())
	{
		return;
	}
	const FPBModeRuleSetting Rule = PBResolveModeRuleForQuickRespawn(this);
	QuickRespawnTotalTime = FMath::Max(Rule.QuickRespawnCoolDownTime, 0.01f);
	QuickRespawnArmTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	bQuickRespawnEnabled = true;
	++GPBRecompNearDeath_EnableQuickRespawn;
}

void APBPlayerController::DisableQuickRespawn()
{
	// native 0x15AB860 (shape port): clear the enabled bit + disarm.
	bQuickRespawnEnabled = false;
	QuickRespawnArmTime = -1.f;
	QuickRespawnTotalTime = 0.f;
	++GPBRecompNearDeath_DisableQuickRespawn;
}

bool APBPlayerController::IsQuickRespawnEnable() const
{
	// UFUNCTION thunk 0x18429C0 (inline body): the enabled bit @0x690.
	return bQuickRespawnEnabled;
}

float APBPlayerController::GetEnableQuickRespawnPercent() const
{
	// native 0x15AFD80 (174B): remaining/total clamped to 0..1 (decompile: GetTimerInterval as divisor,
	// GetTimerRemaining as numerator, <=0 guards). PORT: same math from the armed fields.
	const UWorld* W = GetWorld();
	if (!bQuickRespawnEnabled || !W || QuickRespawnTotalTime <= 0.f)
	{
		return 0.f;
	}
	const float Remaining = FMath::Max(QuickRespawnArmTime + QuickRespawnTotalTime - W->GetTimeSeconds(), 0.f);
	return FMath::Clamp(Remaining / QuickRespawnTotalTime, 0.f, 1.f);
}

float APBPlayerController::GetEnableQuickRespawnRemainTime() const
{
	// native 0x15AFE30 (56B): GetTimerRemaining(handle @0x680).
	const UWorld* W = GetWorld();
	if (!bQuickRespawnEnabled || !W)
	{
		return 0.f;
	}
	return FMath::Max(QuickRespawnArmTime + QuickRespawnTotalTime - W->GetTimeSeconds(), 0.f);
}

void APBPlayerController::ClientRestartAtStartSpot(APBTeamStart* InStartSpot)
{
	// Client RPC (thunks 0x183CA50/0x1841AA0 -> net machinery). PORT loop leg: re-anchor the pawn,
	// restore life status, clear the ZeroHealth payload. 12-17 headless evidence showed respawn must
	// reset the pawn chain (AcknowledgedPawn=0 stuck); real replication acknowledgment is PIE-level.
	++GPBRecompNearDeath_ClientRestartAtStartSpot;
	LastRestartedStartSpot = InStartSpot;   // schema @1648
	if (APBCharacter* Ch = PBCharacter)
	{
		if (InStartSpot)
		{
			Ch->SetActorLocationAndRotation(InStartSpot->GetActorLocation(), InStartSpot->GetActorRotation(), false, nullptr, ETeleportType::TeleportPhysics);
		}
		Ch->LastRestartedStartSpot = InStartSpot;   // schema @8008
		Ch->CharacterLifeStatus = EPBCharacterLifeStatus::Alive;
		Ch->ZeroHealthInfo = FPBZeroHealthInfo{};
		Ch->bReadyInStartSpot = false;
	}
}

void APBPlayerController::ServerQuickRespawn()
{
	// Server RPC port (thunk 0x1843870 -> layered net machinery; body unrecovered). PORT loop (P0-5):
	// authority + AllowQuickRespawn gate -> pick an APBTeamStart (schema: Claimer @0x278 preferred
	// unclaimed) -> revive/anchor via ClientRestartAtStartSpot -> ClientReadyAtStartSpot -> disarm.
	UWorld* W = GetWorld();
	if (!W || !HasAuthority() || !AllowQuickRespawn() || !PBCharacter)
	{
		return;
	}
	APBTeamStart* Chosen = nullptr;
	for (TActorIterator<APBTeamStart> It(W); It; ++It)
	{
		if (!It->Claimer)
		{
			Chosen = *It;
			break;
		}
		if (!Chosen)
		{
			Chosen = *It;
		}
	}
	if (!Chosen)
	{
		return;
	}
	Chosen->Claimer = PBPlayerState;
	ClientRestartAtStartSpot(Chosen);
	PBCharacter->ClientReadyAtStartSpot(Chosen);
	DisableQuickRespawn();
}

// ================= UPBArmorManagerComponent: OnRep_BeDisabledInfo (P0-2) =================

void UPBArmorManagerComponent::OnRep_BeDisabledInfo()
{
	// native 0x15BAA30 (25B):
	//   if (BeDisabledInfo byte @+0x28 & 1)
	//     vtable+0x568(this, (int)DamageTaken@+0x1F8, &DamageEvent@+0x200, Resolve(w@+0x210), Resolve(w@+0x218))
	// i.e. gate on the dispatch flag, then fire the virtual with the OnBeHit signature
	// (float DamageTaken, FDamageEvent&, APawn* PawnInstigator, AActor* DamageCauser).
	if (!BeDisabledInfo.BeDisabledDispatchFlag)
	{
		return;
	}
	DispatchBeDisabled(BeDisabledInfo.DamageTaken, BeDisabledInfo.DamageEvent,
		Cast<APawn>(BeDisabledInfo.PawnInstigator.Get()), BeDisabledInfo.DamageCauser.Get());
}

void UPBArmorManagerComponent::DispatchBeDisabled(float DamageTaken, const FDamageEvent& DamageEvent, APawn* PawnInstigator, AActor* DamageCauser)
{
	// PORT ADAPTATION: the original vtable slot (offset 0x568) target is not identified; the default
	// fires the recorded dispatcher. NOTE (P1-5 layout rule input): the OnBeHit true layout is
	// TMulticastInlineDelegate<void(float, FDamageEvent&, APawn*, AActor*)> -- FDamageEvent is not a
	// reflected struct, so an FScriptDelegate approximation CANNOT marshal this payload (the 12-16
	// class of field mismatch). OnBeHit broadcast stays deferred until the delegate layout rule lands.
	++GPBRecompNearDeath_ArmorDispatch;
	(void)DamageTaken; (void)DamageEvent; (void)PawnInstigator; (void)DamageCauser;
}

// ================= selftest (smoke -world; called from PBRecompSmokeCommandlet.cpp) =================

bool PBRecompNearDeathChainSelfTest(UWorld* W, FString& Out)
{
	int32 Tested = 0, Failed = 0;
	auto Check = [&](const TCHAR* Name, bool bOK)
	{
		++Tested;
		if (!bOK) { ++Failed; Out += FString::Printf(TEXT("FAIL near-death %s\n"), Name); }
	};
	if (!W)
	{
		Out += TEXT("FAIL near-death no world\n");
		return false;
	}

	// mode-rule fixture (save/restore, same pattern as smoke L2328)
	const FPBModeRuleSetting SavedRule = GPBRecompModeRuleSettingFixture;
	const bool SavedRuleSet = GPBRecompModeRuleSettingFixtureSet;
	GPBRecompModeRuleSettingFixture = FPBModeRuleSetting{};
	GPBRecompModeRuleSettingFixture.bAllowQuickRespawn = true;
	GPBRecompModeRuleSettingFixture.QuickRespawnCoolDownTime = 2.0f;
	GPBRecompModeRuleSettingFixtureSet = true;

	// GES listeners for both life events
	UGESAsyncAction_ListenForGameplayEvent* KDL = UGESAsyncAction_ListenForGameplayEvent::ListenForGameplayEvent(
		W, PBRecompGESTag(TEXT("Event.Character.KnockedDown")), false, false, true, nullptr, 0.f, -1, EGESEventMatch::ExactMatch);
	UGESAsyncAction_ListenForGameplayEvent* KLL = UGESAsyncAction_ListenForGameplayEvent::ListenForGameplayEvent(
		W, PBRecompGESTag(TEXT("Event.Character.Killed")), false, false, true, nullptr, 0.f, -1, EGESEventMatch::ExactMatch);
	UPBRecompGESProbe* Probe = NewObject<UPBRecompGESProbe>(GetTransientPackage());
	if (KDL && KLL && Probe)
	{
		KDL->OnMessageReceived.AddDynamic(Probe, &UPBRecompGESProbe::PBProbeGESHandler);
		KLL->OnMessageReceived.AddDynamic(Probe, &UPBRecompGESProbe::PBProbeGESHandler);
		KDL->Activate();
		KLL->Activate();
	}

	// actors: start spot + character + controller (+ player state)
	FActorSpawnParameters SP;
	SP.ObjectFlags |= RF_Transient;
	APBTeamStart* Spot = W->SpawnActor<APBTeamStart>(FVector(100.f, 0.f, 100.f), FRotator::ZeroRotator, SP);
	APBCharacter* C = W->SpawnActor<APBCharacter>(FVector::ZeroVector, FRotator::ZeroRotator, SP);
	APBPlayerController* PC = W->SpawnActor<APBPlayerController>(FVector::ZeroVector, FRotator::ZeroRotator, SP);
	APBPlayerState* PS = NewObject<APBPlayerState>(GetTransientPackage());
	Check(TEXT("spawn spot/char/pc/ps"), Spot != nullptr && C != nullptr && PC != nullptr && PS != nullptr);
	const int32 ClientKD0 = GPBRecompNearDeath_ClientBeKnockedDown;
	const int32 ClientKK0 = GPBRecompNearDeath_ClientBeKilled;
	const int32 Restart0 = GPBRecompNearDeath_ClientRestartAtStartSpot;
	const int32 Armor0 = GPBRecompNearDeath_ArmorDispatch;
	if (C && PC)
	{
		PC->Possess(C);
		PC->PBCharacter = C;
		PC->PBPlayerState = PS;
		C->PBPlayerState = PS;
	}

	// 1) initial state
	Check(TEXT("initial Alive"), C && C->CharacterLifeStatus == EPBCharacterLifeStatus::Alive && C->IsInCharacterLifeStatus(EPBCharacterLifeStatus::Alive));

	// 2) ZeroHealth -> KnockedDown + GES + client RPC
	if (C)
	{
		C->ZeroHealth(FDamageEvent{}, nullptr, C, static_cast<EPBHitZone>(0), 10.0f);
	}
	Check(TEXT("ZeroHealth -> KnockedDown"), C && C->CharacterLifeStatus == EPBCharacterLifeStatus::KnockedDown && C->IsInCharacterLifeStatus(EPBCharacterLifeStatus::KnockedDown));
	Check(TEXT("ZeroHealthInfo payload"), C && C->ZeroHealthInfo.ChangedCharacterLifeStatus == EPBCharacterLifeStatus::KnockedDown
		&& FMath::IsNearlyEqual(C->ZeroHealthInfo.BeKilledImpulseFromAmmo, 10.0f) && C->ZeroHealthInfo.ActorInstigator.Get() == nullptr);
	Check(TEXT("GES KnockedDown delivered"), Probe && Probe->HandlerCalls == 1);
	{
		FPBGameplayEventParam_CharacterBeDisabled KDOut{};
		Check(TEXT("GES KnockedDown payload"), KDL && KDL->GetPayload(KDOut) && KDOut.BeDisabledCharacter == C);
	}
	Check(TEXT("ClientBeKnockedDown routed"), GPBRecompNearDeath_ClientBeKnockedDown == ClientKD0 + 1);

	// 3) armor OnRep path (P0-2): dispatch flag gate + weak resolution
	UPBArmorManagerComponent* Armor = NewObject<UPBArmorManagerComponent>(GetTransientPackage());
	Check(TEXT("armor alloc"), Armor != nullptr);
	if (Armor && C)
	{
		Armor->BeDisabledInfo = FPBBeDisabledInfo{};
		Armor->BeDisabledInfo.DamageTaken = 25.0f;
		Armor->BeDisabledInfo.PawnInstigator = C;
		Armor->BeDisabledInfo.DamageCauser = C;
		Armor->BeDisabledInfo.BeDisabledDispatchFlag = 1;
		Armor->OnRep_BeDisabledInfo();
		Check(TEXT("armor dispatch fired"), GPBRecompNearDeath_ArmorDispatch == Armor0 + 1);
		Armor->BeDisabledInfo.BeDisabledDispatchFlag = 0;
		Armor->OnRep_BeDisabledInfo();
		Check(TEXT("armor dispatch gated"), GPBRecompNearDeath_ArmorDispatch == Armor0 + 1);
	}

	// 4) QuickRespawn face (P0-4)
	Check(TEXT("QR initial disabled"), PC && !PC->IsQuickRespawnEnable());
	Check(TEXT("QR Allow(rule+knocked)"), PC && PC->AllowQuickRespawn());
	if (PC)
	{
		PC->EnableQuickRespawn();
	}
	Check(TEXT("QR Enable"), PC && PC->IsQuickRespawnEnable() && GPBRecompNearDeath_EnableQuickRespawn >= 1);
	{
		const float Pct = PC ? PC->GetEnableQuickRespawnPercent() : -1.f;
		const float Rem = PC ? PC->GetEnableQuickRespawnRemainTime() : -1.f;
		Check(TEXT("QR percent/remain math"), Pct > 0.f && Pct <= 1.f && Rem > 0.f && Rem <= 2.01f && Rem <= Pct * 2.01f);
	}

	// 5) respawn loop (P0-5): ServerQuickRespawn -> ClientRestartAtStartSpot -> ClientReadyAtStartSpot
	if (PC)
	{
		PC->ServerQuickRespawn();
	}
	Check(TEXT("respawn start spot chosen"), PC && PC->LastRestartedStartSpot == Spot);
	Check(TEXT("respawn revives char"), C && C->CharacterLifeStatus == EPBCharacterLifeStatus::Alive && C->LastRestartedStartSpot == Spot && C->bReadyInStartSpot);
	Check(TEXT("respawn client legs"), GPBRecompNearDeath_ClientRestartAtStartSpot == Restart0 + 1 && GPBRecompNearDeath_ClientReadyAtStartSpot >= 1);
	Check(TEXT("QR disarmed after respawn"), PC && !PC->IsQuickRespawnEnable() && PC->GetEnableQuickRespawnPercent() == 0.f);
	Check(TEXT("QR Allow false when alive"), PC && !PC->AllowQuickRespawn());

	// 6) death path
	if (C)
	{
		C->BeKilled(FDamageEvent{}, nullptr, static_cast<EPBHitZone>(0), 5.0f);
	}
	Check(TEXT("BeKilled -> Dead"), C && C->CharacterLifeStatus == EPBCharacterLifeStatus::Dead);
	Check(TEXT("NumDeaths++"), PS && PS->NumDeaths == 1);
	{
		FPBGameplayEventParam_CharacterBeKilled KLOut{};
		Check(TEXT("GES Killed payload"), Probe && Probe->HandlerCalls == 2 && KLL && KLL->GetPayload(KLOut) && KLOut.BeKilledCharacter == C);
	}
	Check(TEXT("ClientBeKilled routed"), GPBRecompNearDeath_ClientBeKilled == ClientKK0 + 1);

	// 7) OnRep_ZeroHealthInfo shape: mirrors the replicated status
	if (C)
	{
		C->CharacterLifeStatus = EPBCharacterLifeStatus::Alive;
		C->ZeroHealthInfo.ChangedCharacterLifeStatus = EPBCharacterLifeStatus::Dead;
		C->OnRep_ZeroHealthInfo();
		Check(TEXT("OnRep_ZeroHealthInfo mirror"), C->CharacterLifeStatus == EPBCharacterLifeStatus::Dead && GPBRecompNearDeath_OnRepZeroHealthInfo == 1);
	}

	if (KDL) { KDL->Cancel(); }
	if (KLL) { KLL->Cancel(); }
	if (Spot) { Spot->Destroy(); }
	if (C) { C->Destroy(); }
	if (PC) { PC->Destroy(); }
	GPBRecompModeRuleSettingFixture = SavedRule;
	GPBRecompModeRuleSettingFixtureSet = SavedRuleSet;

	Out += FString::Printf(TEXT("WORLD native-round43 near-death-chain tested=%d failed=%d (want failed 0)\n"), Tested, Failed);
	return Failed == 0;
}
