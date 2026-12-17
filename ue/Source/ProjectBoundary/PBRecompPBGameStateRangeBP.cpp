// E-stage port of BP class PBGameState_Range_BP (from K2 rewrite / SDK type map).
#include "PBRecompPBGameStateRangeBP.h"
#include "PBRecompUMGShootingRangeWidget.h"

#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"

void APBGameState_Range_BP_C::BeginPlay()
{
	Super::BeginPlay();
	// BP ReceiveBeginPlay -> ExecuteUbergraph_PBGameState_Range_BP(99)
	ExecuteUbergraph_PBGameState_Range_BP(99);
}

void APBGameState_Range_BP_C::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	// BP ReceiveEndPlay stores EndPlayReason in the persistent frame, then jumps to entry 176
	K2Node_Event_EndPlayReason = EndPlayReason;
	ExecuteUbergraph_PBGameState_Range_BP(176);
}

void APBGameState_Range_BP_C::ExecuteUbergraph_PBGameState_Range_BP(int32 EntryPoint)
{
	UUserWidget* CallFunc_Create_ReturnValue = nullptr;

	switch (EntryPoint)
	{
	case 99: goto L_99;
	case 176: goto L_176;
	default: return;
	}

L_10:
	ShootingRangeWidget->RemoveFromParent();
	goto L_181;

L_51:
	ShootingRangeWidget->PBAddWidgetToViewport(EWidgetContainerType::HUD, 0);
	goto L_181;

L_99:
	CallFunc_Create_ReturnValue = UWidgetBlueprintLibrary::Create(this, UUMG_ShootingRangeWidget_C::StaticClass(), nullptr);
	ShootingRangeWidget = (UUMG_ShootingRangeWidget_C*)CallFunc_Create_ReturnValue;
	goto L_51;

L_176:
	goto L_10;

L_181:
	return;
}
