// PBRecompWeaponRescueChain.cpp -- round44 (match-study P1: port_queue P1-4 rescue chain + P1-1 reload face).
// Evidence: GetRescueOtherPercent 0x1564910 (33B exact), GetRescueOtherEscapeTime 0x15648D0 (56B exact),
// GetBeingRescued* 0x1562E70 (150B ICF pair, same timer-helper chain), EndBeingRescued 0x155D100 (282B),
// AllowRescueOther 0x154E6D0 (38B), GetReloadSkippable 0x15F2B60 (32B), OnReloadFinished 0x1603EC0 (40B).
// Timer math convention identical to the round43 QuickRespawn face (world-seconds arm/total fields).
#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "Engine/World.h"

int32 GPBRecompRescue_EndBeingRescued = 0;
int32 GPBRecompWeapon_OnReloadFinished = 0;

// fixture globals (defined in PBRecompPBGameStateTutorialsBP.cpp; smoke sets/restores them)
extern FPBModeRuleSetting GPBRecompModeRuleSettingFixture;
extern bool GPBRecompModeRuleSettingFixtureSet;

// same rule-source route as PBResolveModeRuleForQuickRespawn (PBRecompNearDeathChain.cpp) and the
// GS-side PBGetModeRuleSettingState helpers: fixture -> AuthGameMode(APBGameMode) -> default
static FPBModeRuleSetting PBResolveModeRuleForCharacter(const UObject* WorldContextObject)
{
	if (GPBRecompModeRuleSettingFixtureSet)
	{
		return GPBRecompModeRuleSettingFixture;
	}
	const UWorld* W = WorldContextObject ? WorldContextObject->GetWorld() : nullptr;
	if (W)
	{
		if (const APBGameMode* GM = Cast<APBGameMode>(W->GetAuthGameMode()))
		{
			return GM->GetModeRuleSetting();
		}
	}
	return FPBModeRuleSetting{};
}

static float PBTimerRemaining(const UWorld* W, float ArmTime, float TotalTime)
{
	if (!W || TotalTime <= 0.f)
	{
		return 0.f;
	}
	return FMath::Max(ArmTime + TotalTime - W->GetTimeSeconds(), 0.f);
}

// ================= rescue chain (P1-4) =================

float APBCharacter::GetRescueOtherPercent() const
{
	// native 0x1564910 (33B): if (RescueTime@0xE68 > 0) return GetTimerRemaining(handle@0xE50) / RescueTime; else 1.0
	const UWorld* W = GetWorld();
	if (RescueTime > 0.f)
	{
		return PBTimerRemaining(W, RescueOtherTimerArmTime, RescueOtherTimerTotalTime) / RescueTime;
	}
	return 1.0f;
}

float APBCharacter::GetRescueOtherEscapeTime() const
{
	// native 0x15648D0 (56B): GetTimerRemaining(handle@0xE50)
	return PBTimerRemaining(GetWorld(), RescueOtherTimerArmTime, RescueOtherTimerTotalTime);
}

float APBCharacter::GetBeingRescuedPercent() const
{
	// native 0x1562E70 (150B, ICF pair): timer@0x1800 -> remaining; null/state==2 -> 0.
	// CONTRACT PORT: divisor = schema field BeingRescuedTime@0x1F88 (tail arithmetic unrecovered).
	const UWorld* W = GetWorld();
	if (BeingRescuedTime <= 0.f)
	{
		return 0.f;
	}
	return PBTimerRemaining(W, BeingRescuedTimerArmTime, BeingRescuedTimerTotalTime) / BeingRescuedTime;
}

float APBCharacter::GetBeingRescuedEscapeTime() const
{
	// native 0x1562E70 pair (contract port): GetTimerRemaining(handle@0x1800), default 0
	return PBTimerRemaining(GetWorld(), BeingRescuedTimerArmTime, BeingRescuedTimerTotalTime);
}

void APBCharacter::EndBeingRescued()
{
	// native 0x155D100 (282B) recovered prefix: clear pending-rescue bit (@0x1F80 bit1), zero the
	// session fields; tail = mode-phase list check + IsLocallyControlled gate (vtable+0x6c0) +
	// CharacterLifeStatus==KnockedDown branch -- BOUNDARY (mode/authority machinery unported).
	++GPBRecompRescue_EndBeingRescued;
	BeingRescuedCharacter = nullptr;
	PendingBeingRescuedCharacter = nullptr;
	BeingRescuedTime = 0.f;
	BeingRescuedPercent = 0.f;
	BeingRescuedTimerTotalTime = 0.f;
	BeingRescuedTimerArmTime = -1.f;
	NotifyEndBeingRescued();
}

bool APBCharacter::AllowRescueOther()
{
	// native 0x154E6D0 (38B): mode singleton int @+0x3B4 > 0. PORT: FPBModeRuleSetting.
	// AllowBeRescuedMaxNum > 0 (field-to-offset mapping inferred, fixture/AuthGameMode rule source).
	return PBResolveModeRuleForCharacter(this).AllowBeRescuedMaxNum > 0;
}

void APBCharacter::NotifyEndBeingRescued()
{
	// virtual BP hook (PBCharacter_BP_C.NotifyEndBeingRescued); native default: none.
}

// ================= reload face (P1-1) =================

bool APBWeapon::GetReloadSkippable() const
{
	// native 0x15F2B60 (32B): state-table lookup with literal 9 (Reloading) -> entry bit0 @+0x71.
	const FWeaponState* St = WeaponStatesMap.Find(EPBWeaponState::Reloading);
	return St && St->bReloadSkippable;
}

void APBWeapon::OnReloadFinished()
{
	// native 0x1603EC0 (40B): parent notify dispatch (vtable+0x8b0; no parent impl on our base ->
	// record) then if (state byte @0x4F1 == 10 /*EmptyReload*/) clear reload-loop flag @0x9E bit0.
	++GPBRecompWeapon_OnReloadFinished;
	if (CurrentState == EPBWeaponState::EmptyReload)
	{
		bReloadLoopActive = 0;
	}
}

// ================= selftest (smoke -world; called from PBRecompSmokeCommandlet.cpp) =================

bool PBRecompWeaponRescueChainSelfTest(UWorld* W, FString& Out)
{
	int32 Tested = 0, Failed = 0;
	auto Check = [&](const TCHAR* Name, bool bOK)
	{
		++Tested;
		if (!bOK) { ++Failed; Out += FString::Printf(TEXT("FAIL rescue-weapon %s\n"), Name); }
	};
	if (!W)
	{
		Out += TEXT("FAIL rescue-weapon no world\n");
		return false;
	}

	// rule fixture (save/restore)
	const FPBModeRuleSetting SavedRule = GPBRecompModeRuleSettingFixture;
	const bool SavedRuleSet = GPBRecompModeRuleSettingFixtureSet;
	GPBRecompModeRuleSettingFixture = FPBModeRuleSetting{};
	GPBRecompModeRuleSettingFixture.AllowBeRescuedMaxNum = 2;
	GPBRecompModeRuleSettingFixtureSet = true;

	FActorSpawnParameters SP;
	SP.ObjectFlags |= RF_Transient;
	APBCharacter* Rescuer = W->SpawnActor<APBCharacter>(FVector::ZeroVector, FRotator::ZeroRotator, SP);
	APBCharacter* Patient = W->SpawnActor<APBCharacter>(FVector(50.f, 0.f, 0.f), FRotator::ZeroRotator, SP);
	APBWeapon* Weap = W->SpawnActor<APBWeapon>(FVector::ZeroVector, FRotator::ZeroRotator, SP);
	Check(TEXT("spawn"), Rescuer != nullptr && Patient != nullptr && Weap != nullptr);
	const int32 End0 = GPBRecompRescue_EndBeingRescued;
	const int32 Fin0 = GPBRecompWeapon_OnReloadFinished;
	const float Now = W->GetTimeSeconds();

	// rescue-other percent/escape math (divisor = schema RescueTime)
	if (Rescuer)
	{
		Rescuer->RescueTime = 2.0f;
		Rescuer->RescueOtherTimerArmTime = Now;
		Rescuer->RescueOtherTimerTotalTime = 2.0f;
		const float Pct = Rescuer->GetRescueOtherPercent();
		const float Esc = Rescuer->GetRescueOtherEscapeTime();
		Check(TEXT("rescue-other percent in (0,1]"), Pct > 0.f && Pct <= 1.f);
		Check(TEXT("rescue-other escape = percent * RescueTime"), FMath::IsNearlyEqual(Esc, Pct * 2.0f, 0.02f));
		Rescuer->RescueTime = 0.f;
		Check(TEXT("rescue-other percent no-rescue-time -> 1.0"), Rescuer->GetRescueOtherPercent() == 1.0f);
		Rescuer->RescueTime = 2.0f;
	}
	// being-rescued percent/escape math (divisor = schema BeingRescuedTime)
	if (Patient)
	{
		Patient->BeingRescuedTime = 4.0f;
		Patient->BeingRescuedTimerArmTime = Now;
		Patient->BeingRescuedTimerTotalTime = 4.0f;
		const float Pct = Patient->GetBeingRescuedPercent();
		const float Esc = Patient->GetBeingRescuedEscapeTime();
		Check(TEXT("being-rescued percent in (0,1]"), Pct > 0.f && Pct <= 1.f);
		Check(TEXT("being-rescued escape = percent * BeingRescuedTime"), FMath::IsNearlyEqual(Esc, Pct * 4.0f, 0.04f));
		Patient->BeingRescuedTimerTotalTime = 0.f;
		Check(TEXT("being-rescued no-timer -> 0"), Patient->GetBeingRescuedPercent() == 0.f && Patient->GetBeingRescuedEscapeTime() == 0.f);
		Patient->BeingRescuedTimerTotalTime = 4.0f;
		Patient->BeingRescuedCharacter = Rescuer;
		Patient->EndBeingRescued();
		Check(TEXT("EndBeingRescued clears session"), Patient->BeingRescuedCharacter == nullptr
			&& Patient->PendingBeingRescuedCharacter == nullptr && Patient->BeingRescuedTime == 0.f
			&& GPBRecompRescue_EndBeingRescued == End0 + 1);
	}
	// AllowRescueOther rule gate
	Check(TEXT("AllowRescueOther rule>0"), Rescuer && Rescuer->AllowRescueOther());
	GPBRecompModeRuleSettingFixture.AllowBeRescuedMaxNum = 0;
	Check(TEXT("AllowRescueOther rule=0 -> false"), Rescuer && !Rescuer->AllowRescueOther());

	// weapon reload face
	if (Weap)
	{
		FWeaponState St;
		St.bReloadSkippable = 1;
		Weap->WeaponStatesMap.Add(EPBWeaponState::Reloading, St);
		Check(TEXT("GetReloadSkippable Reloading bit"), Weap->GetReloadSkippable());
		Weap->WeaponStatesMap.Remove(EPBWeaponState::Reloading);
		Check(TEXT("GetReloadSkippable no-entry -> false"), !Weap->GetReloadSkippable());

		Weap->CurrentState = EPBWeaponState::EmptyReload;
		Weap->bReloadLoopActive = 1;
		Weap->OnReloadFinished();
		Check(TEXT("OnReloadFinished EmptyReload clears loop flag"), Weap->bReloadLoopActive == 0 && GPBRecompWeapon_OnReloadFinished == Fin0 + 1);
		Weap->CurrentState = EPBWeaponState::Firing;
		Weap->bReloadLoopActive = 1;
		Weap->OnReloadFinished();
		Check(TEXT("OnReloadFinished Firing keeps flag"), Weap->bReloadLoopActive == 1 && GPBRecompWeapon_OnReloadFinished == Fin0 + 2);
	}

	if (Rescuer) { Rescuer->Destroy(); }
	if (Patient) { Patient->Destroy(); }
	if (Weap) { Weap->Destroy(); }
	GPBRecompModeRuleSettingFixture = SavedRule;
	GPBRecompModeRuleSettingFixtureSet = SavedRuleSet;

	Out += FString::Printf(TEXT("WORLD native-round44 rescue-weapon-chain tested=%d failed=%d (want failed 0)\n"), Tested, Failed);
	return Failed == 0;
}
