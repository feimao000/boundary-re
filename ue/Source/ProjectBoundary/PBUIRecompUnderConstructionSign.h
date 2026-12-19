// bp-b (task-10): K2 rewrite of BP class UMG_UnderConstructionSign_C (full-only; repak_content asset
// UI/.../UMG_UnderConstructionSign.uasset). Parent = UPBUserWidget.
// K2: PreConstruct -> 10: Slash->SetBrushFromTexture(SlashTex); return.  (1-arg call -> bMatchSize default false)
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompUnderConstructionSign.generated.h"

class UImage;
class UTexture2D;

UCLASS()
class UUMG_UnderConstructionSign_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* Slash = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* SlashTex = nullptr;

	bool K2Node_Event_IsDesignTime = false;

	virtual void NativePreConstruct() override;
	void ExecuteUbergraph_UMG_UnderConstructionSign(int32 EntryPoint);
};
