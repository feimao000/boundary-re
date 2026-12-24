// E-stage port of BP class PB_GameInstance_C (from K2 rewrite / SDK type map).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompPBGameInstance.generated.h"

class UUMG_WaterMark_C;

UCLASS()
class UPB_GameInstance_C : public UPBGameInstance
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_WaterMark_C* WaterMarkWidget = nullptr;

	void ExecuteUbergraph_PB_GameInstance(int32 EntryPoint);
	void ReceiveInit();
	void WaterMarkValidityCheck();

	// bp-a r42 online-stack wiring: engine startup -> -LogicServerURL parse -> connectServer chain.
	virtual void Init() override;
	virtual void Shutdown() override;

	// r43: retail DS PreLogin rejects the NULL online platform ("Illegal platform user") -- present
	// as the Steam platform the retail server expects (NMT_Login's OnlinePlatformName field).
	virtual FName GetOnlinePlatformName() const override;
};
