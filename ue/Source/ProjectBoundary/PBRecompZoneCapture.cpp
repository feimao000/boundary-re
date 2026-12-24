// PBRecompZoneCapture.cpp -- round45 (match-study P1-8): capturable-zone face completion +
// occupation tick reconstruction. GameState_Capture/Conquest/Hardcore (PBCoreRecompGameStateChildren)
// consume ZoneStatus(1 CAPTURING/2 LOSING), ZoneName, InitialOwningCampID and the manager events
// UpdateZoneStatusEvent(Zone) / ActiveCapturableZoneEvent(Zone,bIsActive); this file provides the
// native producer side those handlers were waiting on.
// Evidence: schema APBCapturableZoneV2 (all Net fields), EPBZoneStatus values, the 96B OnRep_IsShown
// 0x1678B20 prefix, and the GameState consumption contract. The original native tick body has no
// UFUNCTION anchor (both ActiveCapturableZone thunks route to reflection helpers) -- TickOccupation
// is a PORT ADAPTATION reconstruction from schema field semantics, marked as such.
#include "PBRecompZoneCapture.h"
#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "Engine/World.h"


int32 GPBRecompZone_OnRepIsShown = 0;
int32 GPBRecompZone_UpdateStatusBroadcasts = 0;

// ================= zone face =================

bool APBCapturableZoneV2::IsPlayerIn(APawn* InPawn) const
{
	// auto-getter contract: PlayerPawnsInTheZone membership (schema field @0x248; the array is
	// filled by native overlap wiring -- P1-7 mode-sublevel concern).
	return PlayerPawnsInTheZone.Contains(InPawn);
}

void APBCapturableZoneV2::OnRep_IsShown()
{
	// native 0x1678B20 (96B) prefix: replicated-flag gate -> SetVisible-style vtable dispatch +
	// helper. BOUNDARY: visual consumers (zone meshes/minimap icon) are not ported; record + mirror.
	++GPBRecompZone_OnRepIsShown;
}

// ================= occupation tick (reconstructed) =================

void APBCapturableZoneV2::TickOccupation(float DeltaSeconds)
{
	if (!bIsActived)
	{
		return;
	}
	// camp census over the zone membership
	int32 Attackers = 0, Defenders = 0;
	int32 AttackerCamp = INDEX_NONE;
	for (APawn* P : PlayerPawnsInTheZone)
	{
		const APBPlayerState* PS = P ? Cast<APBPlayerState>(P->GetPlayerState()) : nullptr;
		if (!PS)
		{
			continue;
		}
		const int32 Camp = PS->GetCampID();
		if (OccupyingCampID >= 0 && Camp == OccupyingCampID)
		{
			++Defenders;
		}
		else
		{
			++Attackers;
			if (AttackerCamp == INDEX_NONE)
			{
				AttackerCamp = Camp;
			}
		}
	}
	bContested = Attackers > 0 && Defenders > 0;

	// per-tick accumulation (schema: per-tick arrays indexed by occupier count; time-change fallback)
	float Delta = 0.f;
	if (Attackers > 0 && !bContested)
	{
		if (TheArrayOfOccupationPointIncreaseValuesPerTick.IsValidIndex(Attackers - 1))
		{
			Delta = TheArrayOfOccupationPointIncreaseValuesPerTick[Attackers - 1];
		}
		else
		{
			Delta = OccupationTimeChangeValue;
		}
		ZoneStatus = EPBZoneStatus::CAPTURING;
	}
	else if (Attackers > 0 && bContested)
	{
		ZoneStatus = EPBZoneStatus::CONTESTED;
	}
	else if (OccupationPoint > 0.f)
	{
		Delta = -FMath::Max(DefaultOccupationPointsDecreaseValuePerTick, 0.f);
		ZoneStatus = EPBZoneStatus::LOSING;
	}
	else
	{
		ZoneStatus = OccupyingCampID >= 0 ? EPBZoneStatus::CAPTURE : EPBZoneStatus::INVALID;
	}

	if (Delta != 0.f)
	{
		OccupationPoint = FMath::Clamp(OccupationPoint + Delta, 0.f, FMath::Max(OccupationCompletionPoint, 0.f));
	}

	// completion: camp flip + OnCampIDChanged
	if (OccupationCompletionPoint > 0.f && OccupationPoint >= OccupationCompletionPoint && Attackers > 0 && !bContested && AttackerCamp != OccupyingCampID)
	{
		OccupationPoint = 0.f;
		OccupyingCampID = AttackerCamp;
		OccupationCampID = AttackerCamp;
		ZoneStatus = EPBZoneStatus::CAPTURED;
		for (FScriptDelegate& D : OnCampIDChanged)
		{
			struct { int32 CampID; } Params{ OccupyingCampID };
			PBExecuteScriptDelegate(D, Params);
		}
	}

	// manager event on observable change (the GS handlers re-read the zone each delivery)
	const float StatusKey = (static_cast<float>(static_cast<uint8>(ZoneStatus)) * 1000.f) + static_cast<float>(OccupationCampID) + OccupationPoint;
	if (FMath::Abs(StatusKey - LastBroadcastZoneStatus) > KINDA_SMALL_NUMBER)
	{
		LastBroadcastZoneStatus = StatusKey;
		UWorld* W = GetWorld();
		UPBGameplayEventManager* EM = W ? W->GetSubsystem<UPBGameplayEventManager>() : nullptr;
		if (EM)
		{
			++GPBRecompZone_UpdateStatusBroadcasts;
			for (FScriptDelegate& D : EM->UpdateZoneStatusEvent)
			{
				struct { APBCapturableZoneV2* Zone; } Params{ this };
				PBExecuteScriptDelegate(D, Params);
			}
		}
	}
}

// ================= selftest (smoke -world; called from PBRecompSmokeCommandlet.cpp) =================

bool PBRecompZoneCaptureSelfTest(UWorld* W, FString& Out)
{
	int32 Tested = 0, Failed = 0;
	auto Check = [&](const TCHAR* Name, bool bOK)
	{
		++Tested;
		if (!bOK) { ++Failed; Out += FString::Printf(TEXT("FAIL zone-capture %s\n"), Name); }
	};
	if (!W)
	{
		Out += TEXT("FAIL zone-capture no world\n");
		return false;
	}

	FActorSpawnParameters SP;
	SP.ObjectFlags |= RF_Transient;
	APBCapturableZoneV2* Zone = W->SpawnActor<APBCapturableZoneV2>(FVector::ZeroVector, FRotator::ZeroRotator, SP);
	APawn* PawnA = W->SpawnActor<APawn>(FVector(10.f, 0.f, 0.f), FRotator::ZeroRotator, SP);
	APawn* PawnB = W->SpawnActor<APawn>(FVector(20.f, 0.f, 0.f), FRotator::ZeroRotator, SP);
	APlayerController* PCA = W->SpawnActor<APlayerController>(FVector::ZeroVector, FRotator::ZeroRotator, SP);
	APlayerController* PCB = W->SpawnActor<APlayerController>(FVector::ZeroVector, FRotator::ZeroRotator, SP);
	APBPlayerState* PSA = NewObject<APBPlayerState>(GetTransientPackage());
	APBPlayerState* PSB = NewObject<APBPlayerState>(GetTransientPackage());
	Check(TEXT("spawn"), Zone && PawnA && PawnB && PCA && PCB && PSA && PSB);
	const int32 RepShown0 = GPBRecompZone_OnRepIsShown;
	const int32 Bcast0 = GPBRecompZone_UpdateStatusBroadcasts;

	// camp wiring: PS->MyCampID (schema) via controller possession
	PCA->PlayerState = PSA;
	PCB->PlayerState = PSB;
	if (PSA) { PSA->MyCampID = 1; }
	if (PSB) { PSB->MyCampID = 2; }
	if (PCA && PawnA) { PCA->Possess(PawnA); }
	if (PCB && PawnB) { PCB->Possess(PawnB); }

	// manager event probes (both events the GameState_Capture port subscribes)
	UPBZoneCaptureProbe* Probe = NewObject<UPBZoneCaptureProbe>(GetTransientPackage());
	if (Zone)
	{
		Zone->OccupyingCampID = 1;
		Zone->InitialOwningCampID = 1;
		Zone->OccupationPoint = 0.f;
		Zone->OccupationCompletionPoint = 3.0f;
		Zone->TheArrayOfOccupationPointIncreaseValuesPerTick = { 1.0f };
		Zone->DefaultOccupationPointsDecreaseValuePerTick = 0.5f;
		Zone->bIsActived = true;
	}
	if (Probe && Zone)
	{
		// manager events (the impl broadcasts EM->ActiveCapturableZoneEvent; the zone-level
		// TriggerEvent_ActiveCapturableZone broadcast signature is unrecovered, see PBCoreRecompGameModes.cpp)
		if (UPBGameplayEventManager* EM = W->GetSubsystem<UPBGameplayEventManager>())
		{
			FScriptDelegate DA;
			DA.BindUFunction(Probe, FName(TEXT("OnActiveCapturableZone")));
			EM->ActiveCapturableZoneEvent.Add(DA);
			FScriptDelegate DS;
			DS.BindUFunction(Probe, FName(TEXT("OnUpdateZoneStatus")));
			EM->UpdateZoneStatusEvent.Add(DS);
			FScriptDelegate DC;
			DC.BindUFunction(Probe, FName(TEXT("OnCampIDChanged")));
			Zone->OnCampIDChanged.Add(DC);
		}
	}

	// 1) membership
	if (Zone && PawnA)
	{
		Zone->PlayerPawnsInTheZone = { PawnA };
		Check(TEXT("IsPlayerIn contains"), Zone->IsPlayerIn(PawnA) && !Zone->IsPlayerIn(PawnB));
	}

	// 2) capture tick: attacker camp2 alone -> point grows, CAPTURING, event delivered
	if (Zone && PawnB)
	{
		Zone->PlayerPawnsInTheZone = { PawnB };
		Zone->TickOccupation(0.f);
	}
	Check(TEXT("tick accumulates"), Zone && FMath::IsNearlyEqual(Zone->OccupationPoint, 1.0f));
	Check(TEXT("tick status CAPTURING"), Zone && Zone->ZoneStatus == EPBZoneStatus::CAPTURING);
	Check(TEXT("tick not contested"), Zone && !Zone->bContested);
	Check(TEXT("manager event delivered"), Probe && Probe->StatusCalls >= 1 && Probe->LastStatusZone.Get() == Zone);

	// 3) contested: defender joins
	if (Zone && PawnA && PawnB)
	{
		Zone->PlayerPawnsInTheZone = { PawnA, PawnB };
		Zone->TickOccupation(0.f);
	}
	Check(TEXT("contested detected"), Zone && Zone->bContested && Zone->ZoneStatus == EPBZoneStatus::CONTESTED);

	// 4) completion: attacker alone, tick to flip (2 ticks of +1 from 1.0: 1.0 -> 2.0 -> 3.0@completion -> flip)
	if (Zone && PawnB)
	{
		Zone->PlayerPawnsInTheZone = { PawnB };
		Zone->TickOccupation(0.f);
		Zone->TickOccupation(0.f);
	}
	Check(TEXT("camp flip on completion"), Zone && Zone->OccupyingCampID == 2 && Zone->OccupationCampID == 2 && Zone->ZoneStatus == EPBZoneStatus::CAPTURED);
	Check(TEXT("OnCampIDChanged delivered"), Probe && Probe->CampChangedCalls == 1 && Probe->LastCampID == 2);
	Check(TEXT("point reset after flip"), Zone && Zone->OccupationPoint == 0.f);

	// 5) decay: zone empty -> LOSING path (point grows again from attackers then drains)
	if (Zone && PawnA)
	{
		Zone->PlayerPawnsInTheZone = { PawnA };
		Zone->TickOccupation(0.f);
		Check(TEXT("re-accumulate after flip"), Zone->OccupationPoint == 1.0f && Zone->OccupyingCampID == 2);
		Zone->PlayerPawnsInTheZone.Empty();
		Zone->TickOccupation(0.f);
		Check(TEXT("decay when empty"), FMath::IsNearlyEqual(Zone->OccupationPoint, 0.5f) && Zone->ZoneStatus == EPBZoneStatus::LOSING);
	}

	// 6) ActiveCapturableZone: manager ActiveCapturableZoneEvent + field
	if (Zone)
	{
		Zone->ActiveCapturableZone(false);
		Check(TEXT("ActiveCapturableZone field+event"), Zone->bIsActived == false && Probe && Probe->ActiveCalls == 1 && !Probe->LastActive);
		Zone->TickOccupation(0.f);
		Check(TEXT("inactive zone skipped"), Zone->OccupationPoint == 0.5f);
	}

	// 7) OnRep_IsShown record
	if (Zone)
	{
		Zone->OnRep_IsShown();
		Check(TEXT("OnRep_IsShown record"), GPBRecompZone_OnRepIsShown == RepShown0 + 1);
	}
	Check(TEXT("status broadcasts happened"), GPBRecompZone_UpdateStatusBroadcasts >= Bcast0 + 4);

	if (PawnA) { PawnA->Destroy(); }
	if (PawnB) { PawnB->Destroy(); }
	if (PCA) { PCA->Destroy(); }
	if (PCB) { PCB->Destroy(); }
	if (Zone) { Zone->Destroy(); }

	Out += FString::Printf(TEXT("WORLD native-round45 zone-capture tested=%d failed=%d (want failed 0)\n"), Tested, Failed);
	return Failed == 0;
}
