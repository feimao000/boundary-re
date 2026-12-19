// bp-b (task-10): K2 rewrite of BP class UMG_DisplayActor_C (full-only; repak_content asset
// UI/.../UMG_DisplayActor.uasset). Parent = UUserWidget.
// K2: DisplayActorTexture(InTexture): DisplayActorImage->SetBrushFromTexture(InTexture, true).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompDisplayActor.generated.h"

class UImage;
class UTexture2D;

UCLASS()
class UUMG_DisplayActor_C : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* DisplayActorImage = nullptr;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void DisplayActorTexture(UTexture2D* InTexture);
};
