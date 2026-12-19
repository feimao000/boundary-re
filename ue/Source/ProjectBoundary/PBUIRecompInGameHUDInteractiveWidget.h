// bp-b (task-10): K2 rewrite of BP class UMG_InGameHUD_InteractiveWidget_C
// (reliable asset: work/unpack_ui5/.../UI/HUD_V3/Widget/UMG_InGameHUD_InteractiveWidget.uasset).
// K2 ubergraph: entry 10 does GetPlayerController(self, 0) -> dynamic cast to PBPlayerController;
// both cast branches converge on L_125 return (no side effect). Tick -> 120 -> jump 10.
// RefreshTips() is an empty BP function (return only).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompInGameHUDInteractiveWidget.generated.h"

UCLASS()
class UUMG_InGameHUD_InteractiveWidget_C : public UUserWidget
{
	GENERATED_BODY()

public:
	// BP persistent frame vars (Tick event)
	FGeometry K2Node_Event_MyGeometry;
	float K2Node_Event_InDeltaTime = 0.0f;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	void ExecuteUbergraph_UMG_InGameHUD_InteractiveWidget(int32 EntryPoint);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void RefreshTips();
};
