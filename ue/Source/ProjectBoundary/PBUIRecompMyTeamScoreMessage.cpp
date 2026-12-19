// bp-b (task-10): K2 rewrite of BP class UMG_MyTeamScoreMessage_C.
// K2 ubergraph:
//   [10] DMI := CreateDynamicMaterialInstance(self, Mat_UI_Trans_PlayerScore, "None", 0);
//        MessageBox->SetBrushFromMaterial(DMI); DMI_BackgroundImage := DMI; goto 177
//   L_120: PlayAnimation(ScoringAnimation, 0.0f, 1, Forward, 1.0f, false); goto 177
//   [172] goto 120;  L_177: return
// PreConstruct -> 10; Construct -> 172.
#include "PBUIRecompMyTeamScoreMessage.h"
#include "Misc/CoreMisc.h"   // IsRunningCommandlet (port: no Slate renderer in commandlet)

#include "Components/Image.h"
#include "Kismet/KismetMaterialLibrary.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Animation/WidgetAnimation.h"
#include "CommonTextBlock.h"

void UUMG_MyTeamScoreMessage_C::NativePreConstruct()
{
	Super::NativePreConstruct();
	// BP PreConstruct -> ExecuteUbergraph_UMG_MyTeamScoreMessage(10)
	ExecuteUbergraph_UMG_MyTeamScoreMessage(10);
}

void UUMG_MyTeamScoreMessage_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_UMG_MyTeamScoreMessage(172) -> jump 120
	ExecuteUbergraph_UMG_MyTeamScoreMessage(172);
}

void UUMG_MyTeamScoreMessage_C::ExecuteUbergraph_UMG_MyTeamScoreMessage(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
	{
		UMaterialInstanceDynamic* NewMID = UKismetMaterialLibrary::CreateDynamicMaterialInstance(
			this, Mat_UI_Trans_PlayerScore, NAME_None, EMIDCreationFlags::None);
		if (MessageBox && NewMID)
		{
			// PORT ADAPTATION: commandlet/LP-confirm runs can have Mat null (no render context yet);
	// UImage::SetBrushFromMaterial(nullptr) crashes in FSlateBrush::SetResourceObject when Slate exists.
	if (NewMID && !IsRunningCommandlet()) MessageBox->SetBrushFromMaterial(NewMID);
		}
		DMI_BackgroundImage = NewMID;
		break;
	}
	case 120:
	case 172:
		if (ScoringAnimation)
		{
			PlayAnimation(ScoringAnimation, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, false);
		}
		break;
	default:
		break;
	}
}
