// E-stage port of BP class PB_GameInstance_C (from K2 rewrite / SDK type map).
#include "PBRecompPBGameInstance.h"
#include "PBRecompUMGWaterMark.h"
#include "PBOnlineStack.h"
#include "Misc/NetworkVersion.h"

#include "Engine/EngineTypes.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "GameFramework/PlayerController.h"

void UPB_GameInstance_C::Init()
{
	Super::Init();
	// netver-v1: the Hello checksum must come from the retail-DS override bound in
	// FProjectBoundaryModule::StartupModule (0xE4EFB10E), never from the default "1.0.0" checksum.
	// UEngine::Init's SetProjectVersion("1.0.0.0") already clears the cache; be explicit here so
	// the first travel (which happens ~2s after Init) is guaranteed to rebuild it via the delegate.
	FNetworkVersion::InvalidateNetworkChecksum();
	// bp-a r42: the E-stage ubergraph entry 295 (ReceiveInit -> WaterMark) was never hooked to engine
	// startup; wire it here, then the metaserver login chain (gap_audit 5.3 step 1-2):
	//   -LogicServerURL=<http://host:8000> -> HTTP /connectServer -> gate 6969 handshake -> batch/bpm.
	ExecuteUbergraph_PB_GameInstance(295);
	const FString LogicServerURL = PBRecompOnline::GetLogicServerURL();
	if (!LogicServerURL.IsEmpty())
	{
		UE_LOG(LogTemp, Display, TEXT("PBOnline: -LogicServerURL=%s -> starting login chain"), *LogicServerURL);
		PBRecompOnline::StartChain(LogicServerURL, PBRecompOnline::GetPlayerId(), 15.0f);
	}
	else
	{
		UE_LOG(LogTemp, Display, TEXT("PBOnline: no -LogicServerURL on the command line -> online chain stays dormant"));
	}
}

void UPB_GameInstance_C::Shutdown()
{
	PBRecompOnline::StopChain();
	Super::Shutdown();
}

FName UPB_GameInstance_C::GetOnlinePlatformName() const
{
	// r43: the retail DS PreLogin rejects the NULL OSS platform with "Illegal platform user";
	// the NMT_Login OnlinePlatformName field must say Steam (the platform the retail server runs on).
	return FName(TEXT("Steam"));
}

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
	// r43 fix: entry 295 IS the ReceiveInit event graph -- calling ReceiveInit() here recursed
	// (ReceiveInit -> ExecuteUbergraph(295) -> L_245 -> ReceiveInit ...) until stack overflow in -game.
	CallFunc_IsDedicatedServer_ReturnValue = UKismetSystemLibrary::IsDedicatedServer(this);
	if (!(CallFunc_IsDedicatedServer_ReturnValue)) goto L_164;
	goto L_300;

L_295:
	goto L_245;

L_300:
	return;
}
