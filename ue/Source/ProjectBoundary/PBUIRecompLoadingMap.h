// bp-b (task-10): K2 rewrite of BP class UMG_LoadingMap_C
// (reliable asset: work/unpack_ui5/.../UI/Menu_V2/Widgets/UMG_LoadingMap.uasset).
// K2 ubergraph:
//   [10] delegate.BindUFunction(self, "Rand"); K2_SetTimerDelegate(delegate, 1.5f, false, 0.0f, 0.0f);
//        (falls through into L_86)
//   L_86: [86] N := PBWidgetSwitcher_39->GetNumWidgets(); I := RandomInteger(N);
//              PBWidgetSwitcher_39->SetActiveWidgetIndex(I); goto 228
//   [223] jump -> 86   (Rand() callback)
//   L_228: return
// Construct -> 10.
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompLoadingMap.generated.h"

class UWidgetSwitcher;

UCLASS()
class UUMG_LoadingMap_C : public UPBMainMenuWidget
{
	GENERATED_BODY()

public:
	// BP sub-widget: PBWidgetSwitcher (native UPBWidgetSwitcher : UWidgetSwitcher; bp-a fixed the
	// PBGenerated.h base on 2026-12-19 from UObject -> UWidgetSwitcher so GetNumWidgets()/
	// SetActiveWidgetIndex() resolve).
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPBWidgetSwitcher* PBWidgetSwitcher_39 = nullptr;

	virtual void NativeConstruct() override;

	UFUNCTION()
	void Rand();

	void ExecuteUbergraph_UMG_LoadingMap(int32 EntryPoint);
};
