// bp-b (task-10): K2 rewrite of BP class UMG_DoubleScoreState_C.
#include "PBUIRecompDoubleScoreState.h"

#include "CommonTextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetStringLibrary.h"
#include "Kismet/KismetTextLibrary.h"
#include "GameFramework/GameStateBase.h"

void UUMG_DoubleScoreState_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_UMG_DoubleScoreState(10)
	ExecuteUbergraph_UMG_DoubleScoreState(10);
}

void UUMG_DoubleScoreState_C::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	K2Node_Event_MyGeometry = MyGeometry;
	K2Node_Event_InDeltaTime = InDeltaTime;
	// BP Tick -> ExecuteUbergraph_UMG_DoubleScoreState(60)
	ExecuteUbergraph_UMG_DoubleScoreState(60);
}

void UUMG_DoubleScoreState_C::ExecuteUbergraph_UMG_DoubleScoreState(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
		if (TextBlock_Message) TextBlock_Message->SetText(MessageText);
		break;
	case 60:
	{
		AGameStateBase* GSBase = UGameplayStatics::GetGameState(this);
		APBGameState* GS = Cast<APBGameState>(GSBase);
		if (!GS) break;
		if (GS->RemainingTime <= 0)
		{
			RemoveFromParent();
			break;
		}
		Min = GS->RemainingTime / 60;
		Sec = GS->RemainingTime % 60;
		// K2: tens+ones digits concatenated (Min/10 ++ Min%10), then Sec tens+ones
		const FString MinStr = UKismetStringLibrary::Concat_StrStr(
			UKismetStringLibrary::Conv_IntToString(Min / 10), UKismetStringLibrary::Conv_IntToString(Min % 10));
		if (TextBlock_CountDown_Min) TextBlock_CountDown_Min->SetText(UKismetTextLibrary::Conv_StringToText(MinStr));
		const FString SecStr = UKismetStringLibrary::Concat_StrStr(
			UKismetStringLibrary::Conv_IntToString(Sec / 10), UKismetStringLibrary::Conv_IntToString(Sec % 10));
		if (TextBlock_CountDown_Second) TextBlock_CountDown_Second->SetText(UKismetTextLibrary::Conv_StringToText(SecStr));
		break;
	}
	default:
		break;
	}
}
