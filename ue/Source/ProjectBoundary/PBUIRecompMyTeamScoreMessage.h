// bp-b (task-10): K2 rewrite of BP class UMG_MyTeamScoreMessage_C
// (reliable asset: work/unpack_ui5/.../UI/InGameWidget/CapFlag/UMG_MyTeamScoreMessage.uasset).
// K2 ubergraph entry map: PreConstruct -> 10 (dynamic material on MessageBox); Construct -> 172 -> 120
// (plays ScoringAnimation).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompMyTeamScoreMessage.generated.h"

class UImage;
class UCommonTextBlock;
class UMaterialInterface;
class UMaterialInstanceDynamic;
class UWidgetAnimation;

UCLASS()
class UUMG_MyTeamScoreMessage_C : public UPBMessageBaseWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* MessageBox = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* Mat_UI_Trans_PlayerScore = nullptr;

	// BP persistent member: the MID created in PreConstruct and applied to MessageBox
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInstanceDynamic* DMI_BackgroundImage = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* ScoringAnimation = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCommonTextBlock* TextBlock_Message = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCommonTextBlock* TextBlock_Level = nullptr;

	virtual void NativeConstruct() override;
	virtual void NativePreConstruct() override;

	void ExecuteUbergraph_UMG_MyTeamScoreMessage(int32 EntryPoint);
};
