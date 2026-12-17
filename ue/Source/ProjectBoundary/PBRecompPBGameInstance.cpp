// E-stage port of BP class PB_GameInstance_C (from K2 rewrite / SDK type map).
#include "PBRecompPBGameInstance.h"
#include "PBRecompUMGWaterMark.h"

#include "Engine/EngineTypes.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "GameFramework/PlayerController.h"

void UPB_GameInstance_C::ReceiveInit()
{
	// BP stub: ExecuteUbergraph_PB_GameInstance(295)
	ExecuteUbergraph_PB_GameInstance(295);
	return;
}

void UPB_GameInstance_C::WaterMarkValidityCheck()
{
	// BP stub: ExecuteUbergraph_PB_GameInstance(300)
	ExecuteUbergraph_PB_GameInstance(300);
	return;
}

void UPB_GameInstance_C::ExecuteUbergraph_PB_GameInstance(int32 EntryPoint)
{
	APlayerController* CallFunc_GetPlayerController_ReturnValue = nullptr;
	FTimerDynamicDelegate K2Node_CreateDelegate_OutputDelegate;
	UUMG_WaterMark_C* CallFunc_Create_ReturnValue = nullptr;
	FTimerHandle CallFunc_K2_SetTimerDelegate_ReturnValue;
	bool CallFunc_IsDedicatedServer_ReturnValue = false;

	switch (EntryPoint) { case 295: goto L_295; case 300: goto L_300; default: return; }

L_10:
	CallFunc_GetPlayerController_ReturnValue = UGameplayStatics::GetPlayerController(this, 0);
	CallFunc_Create_ReturnValue = (UUMG_WaterMark_C*)UWidgetBlueprintLibrary::Create(this, UUMG_WaterMark_C::StaticClass(), CallFunc_GetPlayerController_ReturnValue);
	WaterMarkWidget = CallFunc_Create_ReturnValue;
	WaterMarkWidget->PBAddWidgetToViewport(EWidgetContainerType::Menu, 500);
	goto L_300;

L_164:
	// BP CreateDelegate("WaterMarkValidityCheck") -> real UE dynamic delegate bind
	K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("WaterMarkValidityCheck")));
	CallFunc_K2_SetTimerDelegate_ReturnValue = UKismetSystemLibrary::K2_SetTimerDelegate(K2Node_CreateDelegate_OutputDelegate, 0.25f, true, 0.0f, 0.0f);
	goto L_10;

L_245:
	ReceiveInit();
	CallFunc_IsDedicatedServer_ReturnValue = UKismetSystemLibrary::IsDedicatedServer(this);
	if (!(CallFunc_IsDedicatedServer_ReturnValue)) goto L_164;
	goto L_300;

L_295:
	goto L_245;

L_300:
	return;
}
