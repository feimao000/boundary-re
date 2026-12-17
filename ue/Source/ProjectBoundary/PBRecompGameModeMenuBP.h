// E-stage port of BP class PBGameMode_Menu_BP (from K2 rewrite / SDK type map).
// Source: RE/out/k2cpp/sdk_compile_test_PBGameMode_Menu_BP_ubergraph.cpp (SDK-typed version).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompGameModeMenuBP.generated.h"

class UMaterialParameterCollection;

UCLASS()
class APBGameMode_Menu_BP_C : public APBGameMode_Menu
{
	GENERATED_BODY()

public:
	APBGameMode_Menu_BP_C();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SkyColor = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SkyColorCache = 0.0f;

	// BP object constant obj(SkyColorMPC) -> asset ref (default nullptr until wired to the asset)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UMaterialParameterCollection* SkyColorMPC = nullptr;

	// BP persistent-frame variable K2Node_Event_DeltaSeconds: in C++ modelled as a member (was TU-static in the SDK test)
	UPROPERTY(Transient)
	float K2Node_Event_DeltaSeconds = 0.0f;

	// BP events ReceiveBeginPlay/ReceiveTick are BlueprintImplementableEvent on AActor (not virtual) -> use the native virtual hooks
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void ExecuteUbergraph_PBGameMode_Menu_BP(int32 EntryPoint);
};
