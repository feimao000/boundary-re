// bp-a (task-9): BP GameMode cluster ports for the open-source recompiled project.
// Source: OnLine/GameMode/*.uasset K2 bytecode (repak-extracted, see RE/out/bp-a_work/), entries
// mapped from the stub functions' ExecuteUbergraph_<Class>(N) constants (offs2/*.txt dumps).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBCoreRecompGameModes.generated.h"

// Bridge fixtures for the BP's GetWorldSubsystem(this, PBGameplayEventManager / PBWorldManagerV2)
// lookups. In the shipping build these are UWorldSubsystems; PBGenerated types them as UObject
// (generator simplification), so the C++ port resolves them through the GameState's
// PBGameplayEventManager field and, when absent, through these fixtures (set by the smoke
// commandlet / the game bootstrap).
extern UPBGameplayEventManager* GPBCoreRecompGameEventManagerFixture;
extern UPBWorldManagerV2* GPBCoreRecompWorldManagerFixture;

// Observable trace counters (smoke assertions).
extern int32 GPBCoreRecompGmScoreCampCalls;
extern int32 GPBCoreRecompGmLastCampID;
extern int32 GPBCoreRecompGmLastCampPoints;
extern int32 GPBCoreRecompGmScoreTeamCalls;
extern int32 GPBCoreRecompGmLastTeamID;
extern int32 GPBCoreRecompActiveZoneCalls;
extern int32 GPBCoreRecompActiveZoneLastValue;
extern int32 GPBCoreRecompGmResetTrace();

// ---------------------------------------------------------------------------------------------
// PBGameMode_BP_C (base of every match GameMode BP; parent native APBGameMode).
// 5 bytecode functions: CalculateMatchExperience / CalculateFunctionOne / CalculateFunctionTwo /
// CalculateExperience / TruncateFloatCeil (experience curve helpers; no ubergraph).
// ---------------------------------------------------------------------------------------------
UCLASS()
class APBGameMode_BP_C : public APBGameMode
{
	GENERATED_BODY()

public:
	virtual int32 CalculateMatchExperience(int32 PlayerScore) override;

	// BP function bodies (from K2 statements; see RE/out/bp-a_work/offs2/PBGameMode_BP_C.txt).
	int32 CalculateExperience(int32 Score);
	void CalculateFunctionOne(int32 Score, int32 Number1, float Number2, int32 Number3, int32& Result);
	void CalculateFunctionTwo(int32 Score, int32 Number1, float Number2, int32 Number3, int32& Result);
	void TruncateFloatCeil(float InValue, int32 FractionalDigits, int32& OutValue);
};

// ---------------------------------------------------------------------------------------------
// PBGameMode_Rush_BP_C (parent PBGameMode_BP_C). 7 funcs.
// entries: 10 ScorePointByKill / 199 ReceiveTick / 204 K2_OnSetRoundState / 284 SetUpScorePointsEvent /
//          383 ReceiveEndPlay.  KillEvent subscription; active-all-zones on InProgress.
// ---------------------------------------------------------------------------------------------
UCLASS()
class APBGameMode_Rush_BP_C : public APBGameMode_BP_C
{
	GENERATED_BODY()

public:
	APBGameMode_Rush_BP_C();

	virtual void Tick(float DeltaSeconds) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void K2_OnSetRoundState(FName NewState) override;
	virtual void SetUpScorePointsEvent() override;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ScorePointByKill(const FPBEventAttackDetailInfo& EventAttackDetailInfo);

	void ActiveAllCapturableZonesInTheWorld();
	void ExecuteUbergraph_PBGameMode_Rush_BP(int32 EntryPoint);

	FName K2Node_Event_NewState;
	FPBEventAttackDetailInfo K2Node_CustomEvent_EventAttackDetailInfo;
};

// PBGameMode_NavalBoardingRush_BP_C (parent PBGameMode_BP_C) -- bytecode-identical to Rush (entries
// 10/199/204/284/383, same blocks).
UCLASS()
class APBGameMode_NavalBoardingRush_BP_C : public APBGameMode_BP_C
{
	GENERATED_BODY()

public:
	APBGameMode_NavalBoardingRush_BP_C();

	virtual void Tick(float DeltaSeconds) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void K2_OnSetRoundState(FName NewState) override;
	virtual void SetUpScorePointsEvent() override;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ScorePointByKill(const FPBEventAttackDetailInfo& EventAttackDetailInfo);

	void ActiveAllCapturableZonesInTheWorld();
	void ExecuteUbergraph_PBGameMode_NavalBoardingRush_BP(int32 EntryPoint);

	FName K2Node_Event_NewState;
	FPBEventAttackDetailInfo K2Node_CustomEvent_EventAttackDetailInfo;
};

// BP_PBGameMode_Barrage_C (parent PBGameMode_BP_C). 7 funcs.
// entries: 10 ScorePointByKill (ScoreRoundPointsToTeamDirectly(GetGenericTeamId(...),1)) / 203 Tick /
//          208 OnSetRoundState / 288 SetUp / 387 EndPlay.
UCLASS()
class ABP_PBGameMode_Barrage_C : public APBGameMode_BP_C
{
	GENERATED_BODY()

public:
	ABP_PBGameMode_Barrage_C();

	virtual void Tick(float DeltaSeconds) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void K2_OnSetRoundState(FName NewState) override;
	virtual void SetUpScorePointsEvent() override;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ScorePointByKill(const FPBEventAttackDetailInfo& EventAttackDetailInfo);

	void ActiveAllCapturableZonesInTheWorld();
	void ExecuteUbergraph_BP_PBGameMode_Barrage(int32 EntryPoint);

	FName K2Node_Event_NewState;
	FPBEventAttackDetailInfo K2Node_CustomEvent_EventAttackDetailInfo;
};

// ---------------------------------------------------------------------------------------------
// PBGameMode_Purge_BP_C (parent PBGameMode_BP_C). 6 funcs.
// entries: 10 ScorePointFromTeamElimination / 108 SetUp / 207 EndPlay / 306 K2_OnLogout.
// DeathOfTheWholeCampEvent subscription.
// ---------------------------------------------------------------------------------------------
UCLASS()
class APBGameMode_Purge_BP_C : public APBGameMode_BP_C
{
	GENERATED_BODY()

public:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void K2_OnSetRoundState(FName NewState) override;
	virtual void K2_OnLogout(AController* ExitingController) override;
	virtual void SetUpScorePointsEvent() override;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ScorePointFromTeamElimination(int32 CampID);

	void ExecuteUbergraph_PBGameMode_Purge_BP(int32 EntryPoint);

	FName K2Node_Event_NewState;
	AController* K2Node_Event_ExitingController = nullptr;
	int32 K2Node_CustomEvent_CampID = 0;
};

// PBGameMode_High-Noon_BP_C (parent PBGameMode_BP_C). 5 funcs.
// entries: 10 ScorePointFromTeamElimination (CampID==0 ? camp 1 : camp 0, +1) / 108 SetUp / 207 EndPlay.
// NOTE: the BP class name contains '-', which is not a C++ identifier -> UCLASS spelled HighNoon.
UCLASS()
class APBGameMode_HighNoon_BP_C : public APBGameMode_BP_C
{
	GENERATED_BODY()

public:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void SetUpScorePointsEvent() override;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ScorePointFromTeamElimination(int32 CampID);

	void ExecuteUbergraph_PBGameMode_HighNoon_BP(int32 EntryPoint);

	int32 K2Node_CustomEvent_CampID = 0;
};

// PBGameMode_Jousting_BP_C (parent PBGameMode_BP_C). 5 funcs; same bytecode shape as High-Noon.
UCLASS()
class APBGameMode_Jousting_BP_C : public APBGameMode_BP_C
{
	GENERATED_BODY()

public:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void SetUpScorePointsEvent() override;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ScorePointFromTeamElimination(int32 CampID);

	void ExecuteUbergraph_PBGameMode_Jousting_BP(int32 EntryPoint);

	int32 K2Node_CustomEvent_CampID = 0;
};

// BP_PBGameMode_GoldenGun_C (parent PBGameMode_Purge_BP_C). 4 funcs.
// entries: 10 ReceiveBeginPlay (KillEvent.Add(addAmmo)) / 218 addAmmo / 609 ReceiveEndPlay (Remove).
UCLASS()
class ABP_PBGameMode_GoldenGun_C : public APBGameMode_Purge_BP_C
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void addAmmo(const FPBEventAttackDetailInfo& EventAttackDetailInfo);

	void ExecuteUbergraph_BP_PBGameMode_GoldenGun(int32 EntryPoint);

	FPBEventAttackDetailInfo K2Node_CustomEvent_EventAttackDetailInfo;
};

// BP_PBGameMode_GoldenGunRush_C (parent PBGameMode_Rush_BP_C). 4 funcs; same shape as GoldenGun.
UCLASS()
class ABP_PBGameMode_GoldenGunRush_C : public APBGameMode_Rush_BP_C
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void addAmmo(const FPBEventAttackDetailInfo& EventAttackDetailInfo);

	void ExecuteUbergraph_BP_PBGameMode_GoldenGunRush(int32 EntryPoint);

	FPBEventAttackDetailInfo K2Node_CustomEvent_EventAttackDetailInfo;
};

// ---------------------------------------------------------------------------------------------
// PBGameMode_SpecOps_BP_C (parent native PBGameMode). 6 funcs.
// entries: 10 ScorePointFromCapturableZone / 39 OnSetRoundState / 119 SetUp / 218 EndPlay.
// ZoneOccupationScoreIncreaseEvent subscription.
// ---------------------------------------------------------------------------------------------
UCLASS()
class APBGameMode_SpecOps_BP_C : public APBGameMode
{
	GENERATED_BODY()

public:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void K2_OnSetRoundState(FName NewState) override;
	virtual void SetUpScorePointsEvent() override;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ScorePointFromCapturableZone(int32 OccupationCampNum);

	void ActiveAllCapturableZonesInTheWorld();
	void ExecuteUbergraph_PBGameMode_SpecOps_BP(int32 EntryPoint);

	FName K2Node_Event_NewState;
	int32 K2Node_CustomEvent_OccupationCampNum = 0;
};

// ---------------------------------------------------------------------------------------------
// PBGameMode_Capture_BP_C (parent PBGameMode_BP_C). 6 funcs.
// entries: 30 ScorePointFromCapturableZone / 59 OnSetRoundState / 196 SetUp / 295 EndPlay.
// ---------------------------------------------------------------------------------------------
UCLASS()
class APBGameMode_Capture_BP_C : public APBGameMode_BP_C
{
	GENERATED_BODY()

public:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void K2_OnSetRoundState(FName NewState) override;
	virtual void SetUpScorePointsEvent() override;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ScorePointFromCapturableZone(int32 OccupationCampNum);

	void ActiveAllCapturableZonesInTheWorld(bool NewIsActive);
	void ExecuteUbergraph_PBGameMode_Capture_BP(int32 EntryPoint);

	FName K2Node_Event_NewState;
	int32 K2Node_CustomEvent_OccupationCampNum = 0;
};

// PBGameMode_Voxel_BP_C (parent PBGameMode_Capture_BP_C). 1 func: empty ubergraph.
UCLASS()
class APBGameMode_Voxel_BP_C : public APBGameMode_Capture_BP_C
{
	GENERATED_BODY()

public:
	void ExecuteUbergraph_PBGameMode_Voxel_BP(int32 EntryPoint);
};

// ---------------------------------------------------------------------------------------------
// Empty BP GameMode subclasses (0 bytecode functions, but real assets in Online/GameMode/).
// ---------------------------------------------------------------------------------------------
UCLASS()
class ABP_PBGameMode_Developer_C : public APBGameMode_BP_C
{
	GENERATED_BODY()
};

UCLASS()
class ABP_PBGameMode_Test_BP_C : public APBGameMode_BP_C
{
	GENERATED_BODY()
};

UCLASS()
class ABP_PBGameMode_Rush_PVE_Easy_C : public APBGameMode_Rush_BP_C
{
	GENERATED_BODY()
};

UCLASS()
class ABP_PBGameMode_Rush_PVE_Normal_C : public APBGameMode_Rush_BP_C
{
	GENERATED_BODY()
};

UCLASS()
class ABP_PBGameMode_Rush_PVE_Hard_C : public APBGameMode_Rush_BP_C
{
	GENERATED_BODY()
};
