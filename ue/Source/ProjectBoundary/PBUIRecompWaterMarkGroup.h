// bp-b (task-10): K2 rewrite of BP class UMG_WaterMarkGroup_C (full-only; repak_content asset).
// Parent = UUserWidget.
// K2: SetContent(): Text_PlayerID_3->SetText(PlayerID); SteamTextID->SetText(SteamID); Version_3->SetText(Version).
// (the _3/_digits suffixes are K2 FName numbers -> the UPROPERTY names below are the actual member names)
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompWaterMarkGroup.generated.h"

class UTextBlock;

UCLASS()
class UUMG_WaterMarkGroup_C : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* Text_PlayerID_3 = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* SteamTextID = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* Version_3 = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText PlayerID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText SteamID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Version;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SetContent();
};
