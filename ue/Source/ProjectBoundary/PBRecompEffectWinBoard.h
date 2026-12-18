// E-stage port of BP class Effect_WinBoard_C (from K2 rewrite / SDK type map).
// Replaces the empty stub in PBRecompStubs.h (removed there).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompEffectWinBoard.generated.h"

class UWidgetAnimation;
class UImage;
class UTextBlock;
class UTexture2D;

UCLASS()
class UEffect_WinBoard_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	// BP sub-widgets/animations (null until wired)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Summary = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Win = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Lose = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Draw = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* AllyScore = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* EnemyScore = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* AllyTeamName = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* EnemyTeamName = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* AllyLogo = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* EnemyLogo = nullptr;

	// BP members
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* Tex_UI_CampsSD_fade = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* Tex_UI_CampsSE_fade = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 IsSelfWin = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName ResultSoundName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 AllyScore_Value = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 EnemyScore_Value = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText AllyTeamName_Text;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText EnemyTeamName_Text;

	virtual void NativeConstruct() override;

	void ExecuteUbergraph_Effect_WinBoard(int32 EntryPoint);
	void PlayResultSound();
	void WinOrLost();
};
