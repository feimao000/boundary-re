// bp-a (task-9): BP GameMode cluster ports. K2 bytecode -> C++ (see PBCoreRecompGameModes.h).
#include "PBCoreRecompGameModes.h"
#include "PBRecompZoneCapture.h"   // r45: PBExecuteScriptDelegate helper

#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "PBRecompPCDeps.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBCoreGameModes, Log, All);

// ---------------------------------------------------------------------------------------------
// fixtures + trace counters (bridge for GetWorldSubsystem lookups; smoke assertions)
// ---------------------------------------------------------------------------------------------
UPBGameplayEventManager* GPBCoreRecompGameEventManagerFixture = nullptr;
UPBWorldManagerV2* GPBCoreRecompWorldManagerFixture = nullptr;
int32 GPBCoreRecompGmScoreCampCalls = 0;
int32 GPBCoreRecompGmLastCampID = -1;
int32 GPBCoreRecompGmLastCampPoints = 0;
int32 GPBCoreRecompGmScoreTeamCalls = 0;
int32 GPBCoreRecompGmLastTeamID = -1;
int32 GPBCoreRecompActiveZoneCalls = 0;
int32 GPBCoreRecompActiveZoneLastValue = 0;

int32 GPBCoreRecompGmResetTrace()
{
	GPBCoreRecompGmScoreCampCalls = 0;
	GPBCoreRecompGmLastCampID = -1;
	GPBCoreRecompGmLastCampPoints = 0;
	GPBCoreRecompGmScoreTeamCalls = 0;
	GPBCoreRecompGmLastTeamID = -1;
	GPBCoreRecompActiveZoneCalls = 0;
	GPBCoreRecompActiveZoneLastValue = 0;
	return 0;
}

namespace
{
	// BP: GetWorldSubsystem(this, PBGameplayEventManager). Shipping build = UWorldSubsystem; our
	// PBGenerated types it as UObject, so resolve via the GameState's PBGameplayEventManager field
	// first, then the fixture set by the smoke / bootstrap.
	UPBGameplayEventManager* PBGetEventMgr(AActor* Ctx)
	{
		if (Ctx && Ctx->GetWorld())
		{
			if (APBGameState* GS = Cast<APBGameState>(UGameplayStatics::GetGameState(Ctx)))
			{
				if (GS->PBGameplayEventManager)
				{
					return GS->PBGameplayEventManager;
				}
			}
		}
		return GPBCoreRecompGameEventManagerFixture;
	}

	// BP: GetWorldSubsystem(this, PBWorldManagerV2) -- fixture bridge (see header).
	UPBWorldManagerV2* PBGetWorldMgr(AActor* Ctx)
	{
		return GPBCoreRecompWorldManagerFixture;
	}

	void PBActiveAllCapturableZones(AActor* Ctx, bool bNewIsActive)
	{
		UPBWorldManagerV2* WM = PBGetWorldMgr(Ctx);
		if (!WM)
		{
			return;
		}
		const TArray<APBCapturableZoneV2*> Zones = WM->GetCapturableZoneArray();
		for (APBCapturableZoneV2* Zone : Zones)
		{
			if (Zone)
			{
				Zone->ActiveCapturableZone(bNewIsActive);
			}
		}
	}
}

// ---------------------------------------------------------------------------------------------
// native-side surface called by the BP bytecode (SDK declarations added to PBGenerated.h).
// Native bodies are not reconstructed; these are faithful for what the BP observes.
// ---------------------------------------------------------------------------------------------
void APBGameMode::K2_OnSetRoundState(FName NewState)
{
	// BlueprintImplementableEvent default (no-op).
}

void APBGameMode::K2_OnLogout(AController* ExitingController)
{
	// BlueprintImplementableEvent default (no-op).
}

void APBGameMode::SetUpScorePointsEvent()
{
	// BlueprintImplementableEvent default (no-op).
}

void APBGameMode::ScoreRoundPointsToCampDirectly(int32 CampID, int32 ScorePointsForCamp)
{
	// TODO(native): real APBGameMode body (score bookkeeping / GameState round scores) not
	// reconstructed yet. Record the call so the BP-layer ports are observably verified.
	++GPBCoreRecompGmScoreCampCalls;
	GPBCoreRecompGmLastCampID = CampID;
	GPBCoreRecompGmLastCampPoints = ScorePointsForCamp;
	UE_LOG(LogPBCoreGameModes, Verbose, TEXT("ScoreRoundPointsToCampDirectly(camp=%d, points=%d)"), CampID, ScorePointsForCamp);
}

void APBGameMode::ScoreRoundPointsToTeamDirectly(const FGenericTeamId& InGenericTeamId, int32 ScorePointsForTeam)
{
	// TODO(native): real body not reconstructed; record trace.
	++GPBCoreRecompGmScoreTeamCalls;
	GPBCoreRecompGmLastTeamID = static_cast<int32>(InGenericTeamId.GetId());
	UE_LOG(LogPBCoreGameModes, Verbose, TEXT("ScoreRoundPointsToTeamDirectly(team=%d, points=%d)"), GPBCoreRecompGmLastTeamID, ScorePointsForTeam);
}

FPBModeRuleSetting APBGameMode::GetModeRuleSetting() const
{
	return ModeRuleSetting;
}

int32 APBGameMode::CalculateMatchExperience(int32 PlayerScore)
{
	// TODO(native): base-class experience body unknown; BP GameMode overrides it.
	return 0;
}

int32 APBPlayerState::GetCampID() const
{
	// SDK: int32 GetCampID() const. Layout: MyCampID (dumped by Dumper-7).
	return MyCampID;
}

bool APBPlayerState::IsTheLastAliveOfTheTeam() const
{
	// TODO(native): real predicate unknown (queries the life-state of the camp's members). The
	// Purge GameMode logout path only calls it inside a cast/guard; conservative false.
	return false;
}

int32 APBWeapon::GetCurrentAmmo() const
{
	return CurrentAmmo;
}

void APBWeapon::SetCurrentAmmo(int32 Ammo)
{
	CurrentAmmo = Ammo;
}

TArray<APBCapturableZoneV2*> UPBWorldManagerV2::GetCapturableZoneArray() const
{
	// SDK: const TArray<APBCapturableZoneV2*> GetCapturableZoneArray() const -> field copy.
	return PBCapturableZoneArray;
}

void APBCapturableZoneV2::ActiveCapturableZone(bool bNewIsActive)
{
	// round45 upgrade (match-study P1-8): schema bIsActived (Net) + manager ActiveCapturableZoneEvent
	// broadcast -- the GameState_Capture/Conquest/Hardcore port subscribes this event
	// (PBCoreRecompGameStateChildren.cpp CustomEvent_2(Zone, bIsActive)). Counters kept: smoke r30/r35
	// asserts read GPBRecompActiveZoneCalls/LastValue.
	++GPBCoreRecompActiveZoneCalls;
	GPBCoreRecompActiveZoneLastValue = bNewIsActive ? 1 : 0;
	bIsActived = bNewIsActive;
	UWorld* W = GetWorld();
	UPBGameplayEventManager* EM = W ? W->GetSubsystem<UPBGameplayEventManager>() : nullptr;
	if (EM)
	{
		for (FScriptDelegate& D : EM->ActiveCapturableZoneEvent)
		{
			struct { APBCapturableZoneV2* Zone; bool bIsActive; } Params{ this, bNewIsActive };
			PBExecuteScriptDelegate(D, Params);
		}
	}
	// BOUNDARY: BroadcastTriggerEvent_ActiveCapturableZone (0xCAC3B0) signature unrecovered; the
	// TriggerEvent_ActiveCapturableZone delegate array is declared but not broadcast.
}

// =============================================================================================
// APBGameMode_BP_C : experience calculation (5 BP functions, no ubergraph).
// Statements: RE/out/bp-a_work/offs2/PBGameMode_BP_C.txt
// =============================================================================================
void APBGameMode_BP_C::TruncateFloatCeil(float InValue, int32 FractionalDigits, int32& OutValue)
{
	// BP: Conv_FloatToText(InValue, ..., FractionalDigits) -> Conv_TextToString -> Conv_StringToFloat
	//     -> FCeil -> OutValue (int). i.e. round the float to N decimals, then ceil.
	const FString S = FString::Printf(TEXT("%.*f"), FMath::Clamp(FractionalDigits, 0, 6), InValue);
	const float Parsed = FCString::Atof(*S);
	OutValue = FMath::CeilToInt(Parsed);
}

void APBGameMode_BP_C::CalculateFunctionOne(int32 Score, int32 Number1, float Number2, int32 Number3, int32& Result)
{
	const int32 Subtracted = Score - Number1;
	const float AsFloat = static_cast<float>(Subtracted);
	const float Product = AsFloat * Number2;
	int32 Ceiled = 0;
	TruncateFloatCeil(Product, 2, Ceiled);
	Result = Ceiled + Number3;
}

void APBGameMode_BP_C::CalculateFunctionTwo(int32 Score, int32 Number1, float Number2, int32 Number3, int32& Result)
{
	const int32 Subtracted = Score - Number1;
	const float AsFloat = static_cast<float>(Subtracted);
	// BP: Log(A=float(Score-Number1), Base=Number2)
	const float LogValue = FMath::LogX(Number2, AsFloat);
	int32 Ceiled = 0;
	TruncateFloatCeil(LogValue, 2, Ceiled);
	Result = Ceiled + Number3;
}

int32 APBGameMode_BP_C::CalculateExperience(int32 Score)
{
	if (Score < 0)
	{
		return 0;
	}
	if (Score >= 0 && Score <= 200)
	{
		return 500;
	}
	if (Score > 200 && Score <= 1000)
	{
		return 1500;
	}
	if (Score > 1000 && Score <= 1500)
	{
		int32 R = 0;
		CalculateFunctionOne(Score, 1000, 3.0f, 1500, R);
		return R;
	}
	if (Score > 1500 && Score <= 2000)
	{
		int32 R = 0;
		CalculateFunctionOne(Score, 1500, 2.0f, 3000, R);
		return R;
	}
	if (Score > 2000 && Score <= 3000)
	{
		int32 R = 0;
		CalculateFunctionOne(Score, 2000, 1.5f, 4000, R);
		return R;
	}
	{
		int32 R = 0;
		CalculateFunctionTwo(Score, 3000, 1.01f, 5500, R);
		return R;
	}
}

int32 APBGameMode_BP_C::CalculateMatchExperience(int32 PlayerScore)
{
	int32 Result = 0;
	Result = CalculateExperience(PlayerScore);
	return Result;
}

// =============================================================================================
// APBGameMode_Rush_BP_C  (entries 10 / 199 / 204 / 284 / 383)
// =============================================================================================
APBGameMode_Rush_BP_C::APBGameMode_Rush_BP_C()
{
	PrimaryActorTick.bCanEverTick = true;
}

void APBGameMode_Rush_BP_C::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// BP ReceiveTick -> entry 199
	ExecuteUbergraph_PBGameMode_Rush_BP(199);
}

void APBGameMode_Rush_BP_C::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	// BP ReceiveEndPlay -> entry 383
	ExecuteUbergraph_PBGameMode_Rush_BP(383);
}

void APBGameMode_Rush_BP_C::K2_OnSetRoundState(FName NewState)
{
	K2Node_Event_NewState = NewState;
	// BP K2_OnSetRoundState -> entry 204
	ExecuteUbergraph_PBGameMode_Rush_BP(204);
}

void APBGameMode_Rush_BP_C::SetUpScorePointsEvent()
{
	// BP SetUpScorePointsEvent -> entry 284
	ExecuteUbergraph_PBGameMode_Rush_BP(284);
}

void APBGameMode_Rush_BP_C::ScorePointByKill(const FPBEventAttackDetailInfo& EventAttackDetailInfo)
{
	K2Node_CustomEvent_EventAttackDetailInfo = EventAttackDetailInfo;
	// BP custom event ScorePointByKill -> entry 10
	ExecuteUbergraph_PBGameMode_Rush_BP(10);
}

void APBGameMode_Rush_BP_C::ActiveAllCapturableZonesInTheWorld()
{
	PBActiveAllCapturableZones(this, true);
}

void APBGameMode_Rush_BP_C::ExecuteUbergraph_PBGameMode_Rush_BP(int32 EntryPoint)
{
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_2;

	switch (EntryPoint)
	{
	case 10: goto L_10;
	case 199: goto L_199;
	case 204: goto L_204;
	case 284: goto L_284;
	case 383: goto L_383;
	default: return;
	}

L_10:
	{
		AController* Ctl = K2Node_CustomEvent_EventAttackDetailInfo.InstigatorController;
		APBPlayerState* PS = Ctl ? Cast<APBPlayerState>(Ctl->PlayerState) : nullptr;
		if (PS)
		{
			ScoreRoundPointsToCampDirectly(PS->GetCampID(), 1);
		}
	}
	goto L_477;

L_199:
	// empty tick branch
	goto L_477;

L_204:
	if (K2Node_Event_NewState == FName(TEXT("InProgress")))
	{
		ActiveAllCapturableZonesInTheWorld();
	}
	goto L_477;

L_284:
	K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(this, FName(TEXT("ScorePointByKill")));
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M) M->KillEvent.Add(K2Node_CreateDelegate_OutputDelegate_2);
	}
	goto L_477;

L_383:
	// NOTE: the bytecode at entry 383 binds ScorePointByKill and does `KillEvent += delegate`
	// (EX_AddMulticastDelegate, same as entry 284) -- kept verbatim.
	K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("ScorePointByKill")));
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M) M->KillEvent.Add(K2Node_CreateDelegate_OutputDelegate);
	}

L_477:
	return;
}

// =============================================================================================
// APBGameMode_NavalBoardingRush_BP_C  (same shape as Rush: 10/199/204/284/383)
// =============================================================================================
APBGameMode_NavalBoardingRush_BP_C::APBGameMode_NavalBoardingRush_BP_C()
{
	PrimaryActorTick.bCanEverTick = true;
}

void APBGameMode_NavalBoardingRush_BP_C::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	ExecuteUbergraph_PBGameMode_NavalBoardingRush_BP(199);
}

void APBGameMode_NavalBoardingRush_BP_C::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	ExecuteUbergraph_PBGameMode_NavalBoardingRush_BP(383);
}

void APBGameMode_NavalBoardingRush_BP_C::K2_OnSetRoundState(FName NewState)
{
	K2Node_Event_NewState = NewState;
	ExecuteUbergraph_PBGameMode_NavalBoardingRush_BP(204);
}

void APBGameMode_NavalBoardingRush_BP_C::SetUpScorePointsEvent()
{
	ExecuteUbergraph_PBGameMode_NavalBoardingRush_BP(284);
}

void APBGameMode_NavalBoardingRush_BP_C::ScorePointByKill(const FPBEventAttackDetailInfo& EventAttackDetailInfo)
{
	K2Node_CustomEvent_EventAttackDetailInfo = EventAttackDetailInfo;
	ExecuteUbergraph_PBGameMode_NavalBoardingRush_BP(10);
}

void APBGameMode_NavalBoardingRush_BP_C::ActiveAllCapturableZonesInTheWorld()
{
	PBActiveAllCapturableZones(this, true);
}

void APBGameMode_NavalBoardingRush_BP_C::ExecuteUbergraph_PBGameMode_NavalBoardingRush_BP(int32 EntryPoint)
{
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_2;

	switch (EntryPoint)
	{
	case 10: goto L_10;
	case 199: goto L_199;
	case 204: goto L_204;
	case 284: goto L_284;
	case 383: goto L_383;
	default: return;
	}

L_10:
	{
		AController* Ctl = K2Node_CustomEvent_EventAttackDetailInfo.InstigatorController;
		APBPlayerState* PS = Ctl ? Cast<APBPlayerState>(Ctl->PlayerState) : nullptr;
		if (PS)
		{
			ScoreRoundPointsToCampDirectly(PS->GetCampID(), 1);
		}
	}
	goto L_477;

L_199:
	goto L_477;

L_204:
	if (K2Node_Event_NewState == FName(TEXT("InProgress")))
	{
		ActiveAllCapturableZonesInTheWorld();
	}
	goto L_477;

L_284:
	K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(this, FName(TEXT("ScorePointByKill")));
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M) M->KillEvent.Add(K2Node_CreateDelegate_OutputDelegate_2);
	}
	goto L_477;

L_383:
	// bytecode: bind + `KillEvent +=` (same as Rush; kept verbatim).
	K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("ScorePointByKill")));
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M) M->KillEvent.Add(K2Node_CreateDelegate_OutputDelegate);
	}

L_477:
	return;
}

// =============================================================================================
// ABP_PBGameMode_Barrage_C  (entries 10 / 203 / 208 / 288 / 387)
// score by kill -> ScoreRoundPointsToTeamDirectly(GetGenericTeamId(PS), 1)
// =============================================================================================
ABP_PBGameMode_Barrage_C::ABP_PBGameMode_Barrage_C()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ABP_PBGameMode_Barrage_C::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	ExecuteUbergraph_BP_PBGameMode_Barrage(203);
}

void ABP_PBGameMode_Barrage_C::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	ExecuteUbergraph_BP_PBGameMode_Barrage(387);
}

void ABP_PBGameMode_Barrage_C::K2_OnSetRoundState(FName NewState)
{
	K2Node_Event_NewState = NewState;
	ExecuteUbergraph_BP_PBGameMode_Barrage(208);
}

void ABP_PBGameMode_Barrage_C::SetUpScorePointsEvent()
{
	ExecuteUbergraph_BP_PBGameMode_Barrage(288);
}

void ABP_PBGameMode_Barrage_C::ScorePointByKill(const FPBEventAttackDetailInfo& EventAttackDetailInfo)
{
	K2Node_CustomEvent_EventAttackDetailInfo = EventAttackDetailInfo;
	ExecuteUbergraph_BP_PBGameMode_Barrage(10);
}

void ABP_PBGameMode_Barrage_C::ActiveAllCapturableZonesInTheWorld()
{
	PBActiveAllCapturableZones(this, true);
}

void ABP_PBGameMode_Barrage_C::ExecuteUbergraph_BP_PBGameMode_Barrage(int32 EntryPoint)
{
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_2;

	switch (EntryPoint)
	{
	case 10: goto L_10;
	case 203: goto L_203;
	case 208: goto L_208;
	case 288: goto L_288;
	case 387: goto L_387;
	default: return;
	}

L_10:
	{
		AController* Ctl = K2Node_CustomEvent_EventAttackDetailInfo.InstigatorController;
		APBPlayerState* PS = Ctl ? Cast<APBPlayerState>(Ctl->PlayerState) : nullptr;
		if (PS)
		{
			// BP: GetGenericTeamId(PS) -> the BP team identity mirrors MyCampID in this game data
			// (no separate dump field found); approximated with the camp id.
			const FGenericTeamId TeamId(static_cast<uint8>(PS->GetCampID()));
			ScoreRoundPointsToTeamDirectly(TeamId, 1);
		}
	}
	goto L_481;

L_203:
	goto L_481;

L_208:
	if (K2Node_Event_NewState == FName(TEXT("InProgress")))
	{
		ActiveAllCapturableZonesInTheWorld();
	}
	goto L_481;

L_288:
	K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(this, FName(TEXT("ScorePointByKill")));
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M) M->KillEvent.Add(K2Node_CreateDelegate_OutputDelegate_2);
	}
	goto L_481;

L_387:
	// bytecode: bind + `KillEvent +=` (kept verbatim).
	K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("ScorePointByKill")));
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M) M->KillEvent.Add(K2Node_CreateDelegate_OutputDelegate);
	}

L_481:
	return;
}

// =============================================================================================
// APBGameMode_Purge_BP_C  (entries 10 / 108 / 207 / 306)
// =============================================================================================
void APBGameMode_Purge_BP_C::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	ExecuteUbergraph_PBGameMode_Purge_BP(207);
}

void APBGameMode_Purge_BP_C::K2_OnSetRoundState(FName NewState)
{
	K2Node_Event_NewState = NewState;
	ExecuteUbergraph_PBGameMode_Purge_BP(108);
}

void APBGameMode_Purge_BP_C::K2_OnLogout(AController* ExitingController)
{
	K2Node_Event_ExitingController = ExitingController;
	ExecuteUbergraph_PBGameMode_Purge_BP(306);
}

void APBGameMode_Purge_BP_C::SetUpScorePointsEvent()
{
	ExecuteUbergraph_PBGameMode_Purge_BP(108);
}

void APBGameMode_Purge_BP_C::ScorePointFromTeamElimination(int32 CampID)
{
	K2Node_CustomEvent_CampID = CampID;
	ExecuteUbergraph_PBGameMode_Purge_BP(10);
}

void APBGameMode_Purge_BP_C::ExecuteUbergraph_PBGameMode_Purge_BP(int32 EntryPoint)
{
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_2;

	switch (EntryPoint)
	{
	case 10: goto L_10;
	case 108: goto L_108;
	case 207: goto L_207;
	case 306: goto L_306;
	default: return;
	}

L_10:
	if (K2Node_CustomEvent_CampID == 0)
	{
		ScoreRoundPointsToCampDirectly(1, 1);
		goto L_661;
	}
	ScoreRoundPointsToCampDirectly(0, 1);
	goto L_661;

L_108:
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M)
		{
			K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(this, FName(TEXT("ScorePointFromTeamElimination")));
			M->DeathOfTheWholeCampEvent.Add(K2Node_CreateDelegate_OutputDelegate_2);
		}
	}
	goto L_661;

L_207:
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M)
		{
			K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("ScorePointFromTeamElimination")));
			M->DeathOfTheWholeCampEvent.Remove(K2Node_CreateDelegate_OutputDelegate);
		}
	}
	goto L_661;

L_306:
	{
		AController* Ctl = K2Node_Event_ExitingController;
		APBPlayerState* PS = Ctl ? Cast<APBPlayerState>(Ctl->PlayerState) : nullptr;
		if (PS && PS->IsTheLastAliveOfTheTeam())
		{
			const FPBModeRuleSetting Rule = GetModeRuleSetting();
			const int32 Team = (PS->GetCampID() + 1) % FMath::Max(1, Rule.MaxTeamNum);
			ScorePointFromTeamElimination(Team);
		}
	}

L_661:
	return;
}

// =============================================================================================
// APBGameMode_HighNoon_BP_C  (entries 10 / 108 / 207)
// =============================================================================================
void APBGameMode_HighNoon_BP_C::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	ExecuteUbergraph_PBGameMode_HighNoon_BP(207);
}

void APBGameMode_HighNoon_BP_C::SetUpScorePointsEvent()
{
	ExecuteUbergraph_PBGameMode_HighNoon_BP(108);
}

void APBGameMode_HighNoon_BP_C::ScorePointFromTeamElimination(int32 CampID)
{
	K2Node_CustomEvent_CampID = CampID;
	ExecuteUbergraph_PBGameMode_HighNoon_BP(10);
}

void APBGameMode_HighNoon_BP_C::ExecuteUbergraph_PBGameMode_HighNoon_BP(int32 EntryPoint)
{
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_2;

	switch (EntryPoint)
	{
	case 10: goto L_10;
	case 108: goto L_108;
	case 207: goto L_207;
	default: return;
	}

L_10:
	if (K2Node_CustomEvent_CampID == 0)
	{
		ScoreRoundPointsToCampDirectly(1, 1);
		goto L_301;
	}
	ScoreRoundPointsToCampDirectly(0, 1);
	goto L_301;

L_108:
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M)
		{
			K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(this, FName(TEXT("ScorePointFromTeamElimination")));
			M->DeathOfTheWholeCampEvent.Add(K2Node_CreateDelegate_OutputDelegate_2);
		}
	}
	goto L_301;

L_207:
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M)
		{
			K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("ScorePointFromTeamElimination")));
			M->DeathOfTheWholeCampEvent.Remove(K2Node_CreateDelegate_OutputDelegate);
		}
	}

L_301:
	return;
}

// =============================================================================================
// APBGameMode_Jousting_BP_C  (entries 10 / 108 / 207; same blocks as High-Noon)
// =============================================================================================
void APBGameMode_Jousting_BP_C::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	ExecuteUbergraph_PBGameMode_Jousting_BP(207);
}

void APBGameMode_Jousting_BP_C::SetUpScorePointsEvent()
{
	ExecuteUbergraph_PBGameMode_Jousting_BP(108);
}

void APBGameMode_Jousting_BP_C::ScorePointFromTeamElimination(int32 CampID)
{
	K2Node_CustomEvent_CampID = CampID;
	ExecuteUbergraph_PBGameMode_Jousting_BP(10);
}

void APBGameMode_Jousting_BP_C::ExecuteUbergraph_PBGameMode_Jousting_BP(int32 EntryPoint)
{
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_2;

	switch (EntryPoint)
	{
	case 10: goto L_10;
	case 108: goto L_108;
	case 207: goto L_207;
	default: return;
	}

L_10:
	if (K2Node_CustomEvent_CampID == 0)
	{
		ScoreRoundPointsToCampDirectly(1, 1);
		goto L_301;
	}
	ScoreRoundPointsToCampDirectly(0, 1);
	goto L_301;

L_108:
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M)
		{
			K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(this, FName(TEXT("ScorePointFromTeamElimination")));
			M->DeathOfTheWholeCampEvent.Add(K2Node_CreateDelegate_OutputDelegate_2);
		}
	}
	goto L_301;

L_207:
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M)
		{
			K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("ScorePointFromTeamElimination")));
			M->DeathOfTheWholeCampEvent.Remove(K2Node_CreateDelegate_OutputDelegate);
		}
	}

L_301:
	return;
}

// =============================================================================================
// ABP_PBGameMode_GoldenGun_C (entries 10 / 218 / 609)
// =============================================================================================
void ABP_PBGameMode_GoldenGun_C::BeginPlay()
{
	Super::BeginPlay();
	ExecuteUbergraph_BP_PBGameMode_GoldenGun(10);
}

void ABP_PBGameMode_GoldenGun_C::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	ExecuteUbergraph_BP_PBGameMode_GoldenGun(609);
}

void ABP_PBGameMode_GoldenGun_C::addAmmo(const FPBEventAttackDetailInfo& EventAttackDetailInfo)
{
	K2Node_CustomEvent_EventAttackDetailInfo = EventAttackDetailInfo;
	ExecuteUbergraph_BP_PBGameMode_GoldenGun(218);
}

void ABP_PBGameMode_GoldenGun_C::ExecuteUbergraph_BP_PBGameMode_GoldenGun(int32 EntryPoint)
{
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_2;

	switch (EntryPoint)
	{
	case 10: goto L_10;
	case 218: goto L_218;
	case 609: goto L_609;
	default: return;
	}

L_10:
	// BP: local final ReceiveBeginPlay() (parent event; Super::BeginPlay already ran in BeginPlay())
	K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(this, FName(TEXT("addAmmo")));
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M) M->KillEvent.Add(K2Node_CreateDelegate_OutputDelegate_2);
	}
	goto L_633;

L_119:
	K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("addAmmo")));
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M) M->KillEvent.Remove(K2Node_CreateDelegate_OutputDelegate);
	}
	goto L_633;

L_218:
	{
		AController* Ctl = K2Node_CustomEvent_EventAttackDetailInfo.InstigatorController;
		APBPlayerState* PS = Ctl ? Cast<APBPlayerState>(Ctl->PlayerState) : nullptr;
		if (!PS)
		{
			goto L_633;
		}
		APBCharacter_BP_C* Char = Cast<APBCharacter_BP_C>(PS->GetPawn());
		if (!Char)
		{
			goto L_633;
		}
		APBWeapon* Weapon = Char->GetCurrentWeapon();
		if (Weapon)
		{
			const int32 NewAmmo = Weapon->GetCurrentAmmo() + 2;
			Weapon->SetCurrentAmmo(NewAmmo);
		}
	}
	goto L_633;

L_609:
	// BP: local final ReceiveEndPlay(EndPlayReason) (parent event; Super::EndPlay already ran)
	goto L_119;

L_633:
	return;
}

// =============================================================================================
// ABP_PBGameMode_GoldenGunRush_C (entries 10 / 218 / 609; same blocks as GoldenGun)
// =============================================================================================
void ABP_PBGameMode_GoldenGunRush_C::BeginPlay()
{
	Super::BeginPlay();
	ExecuteUbergraph_BP_PBGameMode_GoldenGunRush(10);
}

void ABP_PBGameMode_GoldenGunRush_C::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	ExecuteUbergraph_BP_PBGameMode_GoldenGunRush(609);
}

void ABP_PBGameMode_GoldenGunRush_C::addAmmo(const FPBEventAttackDetailInfo& EventAttackDetailInfo)
{
	K2Node_CustomEvent_EventAttackDetailInfo = EventAttackDetailInfo;
	ExecuteUbergraph_BP_PBGameMode_GoldenGunRush(218);
}

void ABP_PBGameMode_GoldenGunRush_C::ExecuteUbergraph_BP_PBGameMode_GoldenGunRush(int32 EntryPoint)
{
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_2;

	switch (EntryPoint)
	{
	case 10: goto L_10;
	case 218: goto L_218;
	case 609: goto L_609;
	default: return;
	}

L_10:
	K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(this, FName(TEXT("addAmmo")));
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M) M->KillEvent.Add(K2Node_CreateDelegate_OutputDelegate_2);
	}
	goto L_633;

L_119:
	K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("addAmmo")));
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M) M->KillEvent.Remove(K2Node_CreateDelegate_OutputDelegate);
	}
	goto L_633;

L_218:
	{
		AController* Ctl = K2Node_CustomEvent_EventAttackDetailInfo.InstigatorController;
		APBPlayerState* PS = Ctl ? Cast<APBPlayerState>(Ctl->PlayerState) : nullptr;
		if (!PS)
		{
			goto L_633;
		}
		APBCharacter_BP_C* Char = Cast<APBCharacter_BP_C>(PS->GetPawn());
		if (!Char)
		{
			goto L_633;
		}
		APBWeapon* Weapon = Char->GetCurrentWeapon();
		if (Weapon)
		{
			const int32 NewAmmo = Weapon->GetCurrentAmmo() + 2;
			Weapon->SetCurrentAmmo(NewAmmo);
		}
	}
	goto L_633;

L_609:
	goto L_119;

L_633:
	return;
}

// =============================================================================================
// APBGameMode_SpecOps_BP_C (entries 10 / 39 / 119 / 218; parent native APBGameMode)
// =============================================================================================
void APBGameMode_SpecOps_BP_C::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	ExecuteUbergraph_PBGameMode_SpecOps_BP(218);
}

void APBGameMode_SpecOps_BP_C::K2_OnSetRoundState(FName NewState)
{
	K2Node_Event_NewState = NewState;
	ExecuteUbergraph_PBGameMode_SpecOps_BP(39);
}

void APBGameMode_SpecOps_BP_C::SetUpScorePointsEvent()
{
	ExecuteUbergraph_PBGameMode_SpecOps_BP(119);
}

void APBGameMode_SpecOps_BP_C::ScorePointFromCapturableZone(int32 OccupationCampNum)
{
	K2Node_CustomEvent_OccupationCampNum = OccupationCampNum;
	ExecuteUbergraph_PBGameMode_SpecOps_BP(10);
}

void APBGameMode_SpecOps_BP_C::ActiveAllCapturableZonesInTheWorld()
{
	PBActiveAllCapturableZones(this, true);
}

void APBGameMode_SpecOps_BP_C::ExecuteUbergraph_PBGameMode_SpecOps_BP(int32 EntryPoint)
{
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_2;

	switch (EntryPoint)
	{
	case 10: goto L_10;
	case 39: goto L_39;
	case 119: goto L_119;
	case 218: goto L_218;
	default: return;
	}

L_10:
	ScoreRoundPointsToCampDirectly(K2Node_CustomEvent_OccupationCampNum, 1);
	goto L_312;

L_39:
	if (K2Node_Event_NewState == FName(TEXT("InProgress")))
	{
		ActiveAllCapturableZonesInTheWorld();
	}
	goto L_312;

L_119:
	K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(this, FName(TEXT("ScorePointFromCapturableZone")));
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M) M->ZoneOccupationScoreIncreaseEvent.Add(K2Node_CreateDelegate_OutputDelegate_2);
	}
	goto L_312;

L_218:
	K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("ScorePointFromCapturableZone")));
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M) M->ZoneOccupationScoreIncreaseEvent.Remove(K2Node_CreateDelegate_OutputDelegate);
	}

L_312:
	return;
}

// =============================================================================================
// APBGameMode_Capture_BP_C (entries 30 / 59 / 196 / 295)
// =============================================================================================
void APBGameMode_Capture_BP_C::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	ExecuteUbergraph_PBGameMode_Capture_BP(295);
}

void APBGameMode_Capture_BP_C::K2_OnSetRoundState(FName NewState)
{
	K2Node_Event_NewState = NewState;
	ExecuteUbergraph_PBGameMode_Capture_BP(59);
}

void APBGameMode_Capture_BP_C::SetUpScorePointsEvent()
{
	ExecuteUbergraph_PBGameMode_Capture_BP(196);
}

void APBGameMode_Capture_BP_C::ScorePointFromCapturableZone(int32 OccupationCampNum)
{
	K2Node_CustomEvent_OccupationCampNum = OccupationCampNum;
	ExecuteUbergraph_PBGameMode_Capture_BP(30);
}

void APBGameMode_Capture_BP_C::ActiveAllCapturableZonesInTheWorld(bool NewIsActive)
{
	PBActiveAllCapturableZones(this, NewIsActive);
}

void APBGameMode_Capture_BP_C::ExecuteUbergraph_PBGameMode_Capture_BP(int32 EntryPoint)
{
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_2;

	switch (EntryPoint)
	{
	case 30: goto L_30;
	case 59: goto L_59;
	case 196: goto L_196;
	case 295: goto L_295;
	default: return;
	}

L_10:
	ActiveAllCapturableZonesInTheWorld(false);
	goto L_389;

L_30:
	ScoreRoundPointsToCampDirectly(K2Node_CustomEvent_OccupationCampNum, 1);
	goto L_389;

L_59:
	if (K2Node_Event_NewState == FName(TEXT("InProgress")))
	{
		goto L_176;
	}
	if (K2Node_Event_NewState == FName(TEXT("WaitingPostRound")))
	{
		goto L_10;
	}
	goto L_389;

L_176:
	ActiveAllCapturableZonesInTheWorld(true);
	goto L_389;

L_196:
	K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("ScorePointFromCapturableZone")));
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M) M->ZoneOccupationScoreIncreaseEvent.Add(K2Node_CreateDelegate_OutputDelegate);
	}
	goto L_389;

L_295:
	K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(this, FName(TEXT("ScorePointFromCapturableZone")));
	{
		UPBGameplayEventManager* M = PBGetEventMgr(this);
		if (M) M->ZoneOccupationScoreIncreaseEvent.Remove(K2Node_CreateDelegate_OutputDelegate_2);
	}

L_389:
	return;
}

// =============================================================================================
// APBGameMode_Voxel_BP_C (1 func: empty ubergraph, entry unknown; no stub calls it)
// =============================================================================================
void APBGameMode_Voxel_BP_C::ExecuteUbergraph_PBGameMode_Voxel_BP(int32 EntryPoint)
{
	// empty ubergraph (bytecode: computedjump; return)
}
