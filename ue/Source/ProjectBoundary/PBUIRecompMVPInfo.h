// bp-b (task-10): K2 rewrite of BP class UMG_MVPInfo_C (full-only UI class; repak_content asset
// UI/InGameWidget/.../UMG_MVPInfo.uasset). Parent = native UPBMVPInfoWidget (CharacterTexture /
// PlayerDogTag / PlayerCard are TSoftObjectPtr<UTexture2D> there -> inherited).
// K2 ubergraph (entry 15 from Construct; flow stack 295 -> 159):
//   [15] Image_Card->SetBrushFromSoftTexture(PlayerCard, false);
//        Image_CharacterIcon->SetBrushFromSoftTexture(CharacterTexture, false);
//        Image_DogTag->SetBrushFromSoftTexture(PlayerDogTag, false);
//   L_159: TextBlock_CharcherName->SetText(CharacterNameText);
//          TextBlock_PlayerName->SetText(PlayerNameText);
//          TextBlock_Score->SetText(PlayerScoreText);
//   L_295: return
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompMVPInfo.generated.h"

class UImage;
class UTextBlock;

UCLASS()
class UUMG_MVPInfo_C : public UPBMVPInfoWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* Image_Card = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* Image_CharacterIcon = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* Image_DogTag = nullptr;

	// BP member spelling kept ("Charcher")
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* TextBlock_CharcherName = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* TextBlock_PlayerName = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* TextBlock_Score = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText CharacterNameText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText PlayerNameText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText PlayerScoreText;

	virtual void NativeConstruct() override;

	void ExecuteUbergraph_UMG_MVPInfo(int32 EntryPoint);
};
