// E-stage port of BP class PBGameState_Range_BP (from K2 rewrite / SDK type map).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompPBGameStateRangeBP.generated.h"

class UUMG_ShootingRangeWidget_C;

UCLASS()
class APBGameState_Range_BP_C : public APBGameState_Range
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_ShootingRangeWidget_C* ShootingRangeWidget = nullptr;

	// BP persistent frame var K2Node_Event_EndPlayReason (assigned by ReceiveEndPlay)
	EEndPlayReason::Type K2Node_Event_EndPlayReason = EEndPlayReason::Destroyed;

	// BP ReceiveBeginPlay / ReceiveEndPlay -> native virtual hooks
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	void ExecuteUbergraph_PBGameState_Range_BP(int32 EntryPoint);
};
