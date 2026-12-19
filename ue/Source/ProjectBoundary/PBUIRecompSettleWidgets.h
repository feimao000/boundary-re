// bp-b (task-10): K2 rewrite of the end-of-match settle widgets:
//   UMG_SinglePlayerSettle_C (MainMenu/FinalSettle/UMG_SinglePlayerSettle.uasset) : SetPlayerInfo(name, score, kill, death, assist)
//   UMG_MVPPlayerInfo_C      (MainMenu/FinalSettle/UMG_MVPPlayerInfo.uasset)       : SetPlayerInfo(FPlayerMatchResultInfo, IsMVP)
// Both scripted UFunctions only (no ubergraph). Parameter order verified from BP call sites
// (UMG_AllPlayersSettle / UMG_ScoreBoard / UMG_MVPPlayerDisplay).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompSettleWidgets.generated.h"

class UTextBlock;

UCLASS()
class UUMG_SinglePlayerSettle_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* Score = nullptr;

	// BP member spelling kept as authored (lower-case k/d)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* kill = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* death = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* Assist = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* PlayerName = nullptr;

	// BP call sites: SetPlayerInfo(TeamInfo[i].PlayerName, TeamInfo[i].Score, .Kill, .Death, .Assist)
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SetPlayerInfo(const FString& InPlayerName, int32 InScore, int32 InKill, int32 InDeath, int32 InAssist);
};

UCLASS()
class UUMG_MVPPlayerInfo_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* PlayerName = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* KillNumber = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* MVPTitle = nullptr;

	// BP call sites: SetPlayerInfo(MVPInfo, true) / SetPlayerInfo(SVPInfo, false).
	// Plain C++ method (not UFUNCTION): FPlayerMatchResultInfo is not BlueprintType in PBGenerated.h,
	// so UHT rejects it as a BlueprintCallable parameter. Callers in this port call it directly.
	void SetPlayerInfo(const FPlayerMatchResultInfo& InPlayerMatchInfo, bool IsMVP);
};
