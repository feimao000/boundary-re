// E-stage port of BP class WaitingToRestartProgress (from K2 rewrite / SDK type map).
#include "PBRecompWaitingToRestartProgress.h"

#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetTextLibrary.h"
#include "Kismet/GameplayStatics.h"

// TODO(E): native UPBGameplayStatics::GetModeRuleSetting is not reconstructed in this project yet.
// Placeholder returns a default-constructed FPBModeRuleSetting (RespawnWaveIntervalTime = 0). NOT behaviour-verified.
static FPBModeRuleSetting PBGetModeRuleSettingPlaceholder(const UObject* WorldContextObject)
{
	return FPBModeRuleSetting();
}

UWaitingToRestartProgress_C::UWaitingToRestartProgress_C()
{
}

void UWaitingToRestartProgress_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_WaitingToRestartProgress(189)
	ExecuteUbergraph_WaitingToRestartProgress(189);
}

void UWaitingToRestartProgress_C::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	// BP Tick stores Geometry/DeltaTime in the persistent frame, then jumps to entry 699
	K2Node_Event_MyGeometry = MyGeometry;
	K2Node_Event_InDeltaTime = InDeltaTime;
	ExecuteUbergraph_WaitingToRestartProgress(699);
}

void UWaitingToRestartProgress_C::ExecuteUbergraph_WaitingToRestartProgress(int32 EntryPoint)
{
	float CallFunc_SafeDivide_ReturnValue = 0;
	float CallFunc_Conv_IntToFloat_ReturnValue = 0;
	float CallFunc_Conv_IntToFloat_ReturnValue_2 = 0;
	float CallFunc_Subtract_FloatFloat_ReturnValue = 0;
	float CallFunc_FMax_ReturnValue = 0;
	int32 CallFunc_GetRemainingTime_ReturnValue = 0;
	int32 CallFunc_GetRemainingTime_ReturnValue_2 = 0;
	int32 CallFunc_Percent_IntInt_ReturnValue = 0;
	int32 CallFunc_Percent_IntInt_ReturnValue_2 = 0;
	int32 CallFunc_Subtract_IntInt_ReturnValue = 0;
	bool K2Node_DynamicCast_bSuccess = false;
	bool K2Node_DynamicCast_bSuccess_2 = false;
	bool CallFunc_LessEqual_IntInt_ReturnValue = false;
	APBGameState* K2Node_DynamicCast_AsPBGame_State = nullptr;
	APBGameState* K2Node_DynamicCast_AsPBGame_State_2 = nullptr;
	AGameStateBase* CallFunc_GetGameState_ReturnValue = nullptr;
	AGameStateBase* CallFunc_GetGameState_ReturnValue_2 = nullptr;
	FPBModeRuleSetting CallFunc_GetModeRuleSetting_ReturnValue;
	FPBModeRuleSetting CallFunc_GetModeRuleSetting_ReturnValue_2;
	UMaterialInstanceDynamic* CallFunc_GetDynamicMaterial_ReturnValue = nullptr;
	FFormatArgumentData K2Node_MakeStruct_FormatArgumentData;
	TArray<FFormatArgumentData> K2Node_MakeArray_Array;
	FText CallFunc_Format_ReturnValue;

	switch (EntryPoint) { case 189: goto L_189; case 699: goto L_699; default: return; }

L_10:
	CallFunc_GetDynamicMaterial_ReturnValue = ProgressBar->GetDynamicMaterial();
	CallFunc_SafeDivide_ReturnValue = UKismetMathLibrary::SafeDivide(TheTimeOfWaitToRestart, InitTheTimeOfWaitToRestart);
	CallFunc_GetDynamicMaterial_ReturnValue->SetScalarParameterValue(FName(TEXT("Progress")), CallFunc_SafeDivide_ReturnValue);
	goto L_1525;

L_157:
	TheTimeOfWaitToRestart = InitTheTimeOfWaitToRestart;
	goto L_1525;

L_189:
	CallFunc_GetGameState_ReturnValue = UGameplayStatics::GetGameState(this);
	K2Node_DynamicCast_AsPBGame_State = Cast<APBGameState>(CallFunc_GetGameState_ReturnValue);
	K2Node_DynamicCast_bSuccess = (K2Node_DynamicCast_AsPBGame_State != nullptr);
	if (!(K2Node_DynamicCast_bSuccess)) goto L_1525;
	CallFunc_GetModeRuleSetting_ReturnValue = PBGetModeRuleSettingPlaceholder(this);
	// BP calls APBGameState::GetRemainingTime() (native, not in PBGenerated) -> read the field it exposes
	CallFunc_GetRemainingTime_ReturnValue = K2Node_DynamicCast_AsPBGame_State->RemainingTime;
	CallFunc_Percent_IntInt_ReturnValue = UKismetMathLibrary::Percent_IntInt(CallFunc_GetRemainingTime_ReturnValue, CallFunc_GetModeRuleSetting_ReturnValue.RespawnWaveIntervalTime);
	CallFunc_Subtract_IntInt_ReturnValue = UKismetMathLibrary::Subtract_IntInt(CallFunc_GetRemainingTime_ReturnValue, CallFunc_Percent_IntInt_ReturnValue);
	DestTime = CallFunc_Subtract_IntInt_ReturnValue;
	CallFunc_GetModeRuleSetting_ReturnValue = PBGetModeRuleSettingPlaceholder(this);
	CallFunc_GetRemainingTime_ReturnValue = K2Node_DynamicCast_AsPBGame_State->RemainingTime;
	CallFunc_Percent_IntInt_ReturnValue = UKismetMathLibrary::Percent_IntInt(CallFunc_GetRemainingTime_ReturnValue, CallFunc_GetModeRuleSetting_ReturnValue.RespawnWaveIntervalTime);
	CallFunc_Conv_IntToFloat_ReturnValue = UKismetMathLibrary::Conv_IntToFloat(CallFunc_Percent_IntInt_ReturnValue);
	InitTheTimeOfWaitToRestart = CallFunc_Conv_IntToFloat_ReturnValue;
	goto L_157;

L_699:
	CallFunc_GetGameState_ReturnValue_2 = UGameplayStatics::GetGameState(this);
	K2Node_DynamicCast_AsPBGame_State_2 = Cast<APBGameState>(CallFunc_GetGameState_ReturnValue_2);
	K2Node_DynamicCast_bSuccess_2 = (K2Node_DynamicCast_AsPBGame_State_2 != nullptr);
	if (!(K2Node_DynamicCast_bSuccess_2)) goto L_1525;
	CallFunc_GetRemainingTime_ReturnValue_2 = K2Node_DynamicCast_AsPBGame_State_2->RemainingTime;
	RemainingTime = CallFunc_GetRemainingTime_ReturnValue_2;
	CallFunc_LessEqual_IntInt_ReturnValue = UKismetMathLibrary::LessEqual_IntInt(RemainingTime, DestTime);
	if (!(CallFunc_LessEqual_IntInt_ReturnValue)) goto L_947;
	RemoveFromParent();
	goto L_1525;

L_947:
	CallFunc_Subtract_FloatFloat_ReturnValue = UKismetMathLibrary::Subtract_FloatFloat(TheTimeOfWaitToRestart, K2Node_Event_InDeltaTime);
	CallFunc_FMax_ReturnValue = UKismetMathLibrary::FMax(CallFunc_Subtract_FloatFloat_ReturnValue, 0.0f);
	TheTimeOfWaitToRestart = CallFunc_FMax_ReturnValue;
	CallFunc_GetModeRuleSetting_ReturnValue_2 = PBGetModeRuleSettingPlaceholder(this);
	CallFunc_Percent_IntInt_ReturnValue_2 = UKismetMathLibrary::Percent_IntInt(RemainingTime, CallFunc_GetModeRuleSetting_ReturnValue_2.RespawnWaveIntervalTime);
	CallFunc_Conv_IntToFloat_ReturnValue_2 = UKismetMathLibrary::Conv_IntToFloat(CallFunc_Percent_IntInt_ReturnValue_2);
	K2Node_MakeStruct_FormatArgumentData.ArgumentName = FString(TEXT("Time"));
	K2Node_MakeStruct_FormatArgumentData.ArgumentValueType = EFormatArgumentType::Float;
	K2Node_MakeStruct_FormatArgumentData.ArgumentValue = FText::FromString(TEXT(" {Time}s"));
	K2Node_MakeStruct_FormatArgumentData.ArgumentValueInt = 0;
	K2Node_MakeStruct_FormatArgumentData.ArgumentValueFloat = CallFunc_Conv_IntToFloat_ReturnValue_2;
	K2Node_MakeStruct_FormatArgumentData.ArgumentValueGender = ETextGender::Masculine;
	K2Node_MakeArray_Array.Reset();
	CallFunc_Format_ReturnValue = UKismetTextLibrary::Format(FText::FromString(TEXT(" {Time}s")), K2Node_MakeArray_Array);
	CountDownText->SetText(CallFunc_Format_ReturnValue);
	goto L_10;

L_1525:
	return;
}
