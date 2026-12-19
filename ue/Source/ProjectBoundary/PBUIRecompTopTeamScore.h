// bp-b (task-10): K2 rewrite of BP class UMG_TopTeamScore_C
// (reliable asset: work/unpack_ui5/.../UI/InGameWidget/TopScopeBar/UMG_TopTeamScore.uasset).
// K2 ubergraph [10]: TeamScore->SetText(TeamInfoUI.TeamScoreText);
//   if (TeamInfoUI.bIsMyTeam): tint (0.2,0.578947,1.0,1) + TeamBG brush = Inst_NormalHUD_CampGradual_Ally
//   else:                      tint (1.0,0.105263,0.0,1) + TeamBG brush = Inst_NormalHUD_CampGradual_Enemy
// K2_SetTeamScore -> ExecuteUbergraph(10).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompTopTeamScore.generated.h"

class UTextBlock;
class UImage;
class UMaterialInterface;

UCLASS()
class UUMG_TopTeamScore_C : public UPBTeamInfoWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* TeamScore = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* TeamBG = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* Inst_NormalHUD_CampGradual_Ally = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* Inst_NormalHUD_CampGradual_Enemy = nullptr;

	// BP struct member (FPBTeamInfo_UI is not BlueprintType in PBGenerated.h -> plain member)
	FPBTeamInfo_UI TeamInfoUI;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void K2_SetTeamScore();

	void ExecuteUbergraph_UMG_TopTeamScore(int32 EntryPoint);
};
