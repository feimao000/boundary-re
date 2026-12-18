// E-stage port of BP class Effect_SubWinBoard_C (from K2 rewrite / SDK type map).
// Replaces the empty stub in PBRecompStubs.h (removed there).
// NOTE: ubergraph tail bytecode (4105..4348) was truncated in analysis; those entries are
//       wired to documented empty branches (see cpp).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompEffectSubWinBoard.generated.h"

class UWidgetAnimation;
class UImage;
class UTextBlock;
class UTexture2D;

// approximation of FPBRoundResult (Dumper pad-only struct); fields used by the BP port
USTRUCT()
struct FPBRecompRoundResult
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	uint8 Result = 0;

	UPROPERTY(EditAnywhere)
	bool bFinalRound = false;
};

UCLASS()
class UEffect_SubWinBoard_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	// BP animations (null until wired)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Result_AllyWin = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Result_EnemyWin = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Result_Draw = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Finish_WIthScore = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Finish_Normal = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* ShowBlackBG = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* ExchangeTeam = nullptr;

	// BP sub-widgets
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* WinText = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* LostText = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* DrawText = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* Ally_Score = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* Enemy_Score = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* AllyTeamName = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* EnemyTeamName = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* AllyLogo = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* EnemyLogo = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* Tex_UI_CampsSD_fade = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* Tex_UI_CampsSE_fade = nullptr;

	// BP members / persistent frame vars
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 RoundNum = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 AllyScore = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 EnemyScore = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsExchangeTeam = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName Name;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName K2Node_CustomEvent_FinishAnimationName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText AllyTeamName_Text;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText EnemyTeamName_Text;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	void ExecuteUbergraph_Effect_SubWinBoard(int32 EntryPoint);
	void Init(FName FinishAnimationName);
	void StartShow();
	void ChangeTeam();
	void PlayResult_OP_SKM();
	void PlayFinish_FC_TDM();
	void PlayFinish_OP_SKM();
	void PlayFinished();
	void ResultPause();
	void Pause_Exchange();
	void AnimEvent_PlayFInish_FC_TDM();
	void SequenceEvent();
};
