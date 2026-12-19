// bp-b (task-10): K2 rewrite of BP class UMG_KillerInfo_C (full-only UI class; repak_content asset
// UI/InGameWidget/.../UMG_KillerInfo.uasset). Parent = native UPBKillerInfoWidget (which owns
// PlayerDogTag / PlayerCard as TSoftObjectPtr<UTexture2D> -> inherited, not redeclared).
// K2 ubergraph [10]:
//   Image_DogTag->SetBrushFromSoftTexture(PlayerDogTag, false);
//   Image_Card->SetBrushFromSoftTexture(PlayerCard, false);
//   TextBlock_Level->SetText(PlayerLevelText);
//   TextBlock_PlayerName->SetText(KillerName);
// K2_RefreshKillerInfo -> ExecuteUbergraph(197) -> jump 10.
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompKillerInfo.generated.h"

class UImage;
class UTextBlock;

UCLASS()
class UUMG_KillerInfo_C : public UPBKillerInfoWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* Image_DogTag = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* Image_Card = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* Image_Level = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* TextBlock_Level = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* TextBlock_PlayerName = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText PlayerLevelText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText KillerName;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void K2_RefreshKillerInfo();

	void ExecuteUbergraph_UMG_KillerInfo(int32 EntryPoint);
};
