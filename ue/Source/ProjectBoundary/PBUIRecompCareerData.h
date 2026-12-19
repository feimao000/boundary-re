// bp-b (task-10): K2 rewrite of BP class UMG_DetailedCareerData_C (full-only; repak_content asset).
// Parent = native UPBProfileGeneralWidget.
// K2: ubergraph empty; SetValue(InTitle, InText): Title->SetText(InTitle); ValueText->SetText(InText).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompCareerData.generated.h"

class UTextBlock;

UCLASS()
class UUMG_DetailedCareerData_C : public UPBProfileGeneralWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* Title = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* ValueText = nullptr;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SetValue(const FText& InTitle, const FText& InText);
};
