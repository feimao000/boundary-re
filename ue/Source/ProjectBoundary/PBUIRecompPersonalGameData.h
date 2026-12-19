// bp-b (task-10): K2 rewrite of BP class UMG_PersonalGameData_C
// (reliable asset: work/unpack_ui5/.../UI/MainMenu/FinalSettle/UMG_PersonalGameData.uasset).
// K2 ubergraph (entry 15 from K2_SetPlayerGameData): PushExecutionFlow(622/459/242) chain sets 11 text
// blocks from the FPBPersonalData_UI member PersonalDataUI, popping 242 -> 459 -> 622 -> return.
//   group 1: ScoreText, KillsText, DeathsText, AssistsText
//   group 2: HeadShotText, LKText, ACCText, AKDText
//   group 3: SPMText, KSText, KDText
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompPersonalGameData.generated.h"

class UTextBlock;

UCLASS()
class UUMG_PersonalGameData_C : public UPBPersonalDataWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* ScoreText = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* KillsText = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* DeathsText = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* AssistsText = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* HeadShotText = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* LKText = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* ACCText = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* AKDText = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* SPMText = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* KSText = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* KDText = nullptr;

	// BP struct member (FPBPersonalData_UI is not BlueprintType in PBGenerated.h -> plain member)
	FPBPersonalData_UI PersonalDataUI;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void K2_SetPlayerGameData();

	void ExecuteUbergraph_UMG_PersonalGameData(int32 EntryPoint);
};
