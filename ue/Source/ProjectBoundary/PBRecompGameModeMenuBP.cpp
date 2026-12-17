// E-stage port of BP class PBGameMode_Menu_BP (from K2 rewrite / SDK type map).
#include "PBRecompGameModeMenuBP.h"

#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetMaterialLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialParameterCollection.h"

APBGameMode_Menu_BP_C::APBGameMode_Menu_BP_C()
{
	PrimaryActorTick.bCanEverTick = true;
}

void APBGameMode_Menu_BP_C::BeginPlay()
{
	Super::BeginPlay();
	// BP ReceiveBeginPlay -> ExecuteUbergraph_PBGameMode_Menu_BP(312)
	ExecuteUbergraph_PBGameMode_Menu_BP(312);
}

void APBGameMode_Menu_BP_C::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// BP ReceiveTick stores DeltaSeconds in the persistent frame, then jumps to entry 255
	K2Node_Event_DeltaSeconds = DeltaSeconds;
	ExecuteUbergraph_PBGameMode_Menu_BP(255);
}

void APBGameMode_Menu_BP_C::ExecuteUbergraph_PBGameMode_Menu_BP(int32 EntryPoint)
{
	float CallFunc_GetScalarParameterValue_ReturnValue = 0;
	float CallFunc_FInterpTo_ReturnValue = 0;
	bool CallFunc_EqualEqual_FloatFloat_ReturnValue = false;
	TArray<AActor*> CallFunc_GetAllActorsWithTag_OutActors;
	bool CallFunc_Array_IsValidIndex_ReturnValue = false;
	APlayerController* CallFunc_GetPlayerControllerFromID_ReturnValue = nullptr;
	AActor* CallFunc_Array_Get_Item = nullptr;

	switch (EntryPoint) { case 255: goto L_255; case 312: goto L_312; default: return; }

L_10:
	CallFunc_GetScalarParameterValue_ReturnValue = UKismetMaterialLibrary::GetScalarParameterValue(this, SkyColorMPC, FName(TEXT("TurnWhite")));
	CallFunc_FInterpTo_ReturnValue = UKismetMathLibrary::FInterpTo(CallFunc_GetScalarParameterValue_ReturnValue, SkyColor, K2Node_Event_DeltaSeconds, 1.5f);
	UKismetMaterialLibrary::SetScalarParameterValue(this, SkyColorMPC, FName(TEXT("TurnWhite")), CallFunc_FInterpTo_ReturnValue);
	CallFunc_FInterpTo_ReturnValue = UKismetMathLibrary::FInterpTo(CallFunc_GetScalarParameterValue_ReturnValue, SkyColor, K2Node_Event_DeltaSeconds, 1.5f);
	SkyColorCache = CallFunc_FInterpTo_ReturnValue;
	goto L_565;

L_255:
	CallFunc_EqualEqual_FloatFloat_ReturnValue = UKismetMathLibrary::EqualEqual_FloatFloat(SkyColor, SkyColorCache);
	if (!(CallFunc_EqualEqual_FloatFloat_ReturnValue)) goto L_10;
	goto L_565;

L_312:
	CallFunc_GetAllActorsWithTag_OutActors = TArray<AActor*>();
	UGameplayStatics::GetAllActorsWithTag(this, FName(TEXT("MainMenu")), CallFunc_GetAllActorsWithTag_OutActors);
	// BP's wildcard KismetArrayLibrary.Array_IsValidIndex/Array_Get -> TArray's own methods in UE C++
	CallFunc_Array_IsValidIndex_ReturnValue = CallFunc_GetAllActorsWithTag_OutActors.IsValidIndex(0);
	if (!(CallFunc_Array_IsValidIndex_ReturnValue)) goto L_565;
	CallFunc_GetPlayerControllerFromID_ReturnValue = UGameplayStatics::GetPlayerControllerFromID(this, 0);
	CallFunc_Array_Get_Item = CallFunc_GetAllActorsWithTag_OutActors[0];
	if (CallFunc_GetPlayerControllerFromID_ReturnValue != nullptr)
	{
		CallFunc_GetPlayerControllerFromID_ReturnValue->SetViewTargetWithBlend(CallFunc_Array_Get_Item, 0.0f, EViewTargetBlendFunction::VTBlend_Linear, 0.0f, false);
	}

L_565:
	return;
}
