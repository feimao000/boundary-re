// bp-b (task-10): K2 rewrite of the CapFlag HUD message widgets (see header for asset/entry map).
// K2 ubergraph (all four share the same shape):
//   UMG_EnemyTeamCapFlagMessage / UMG_MyTeamCapFlagMessage / UMG_NormalFlagMessage:
//     [50] TextBlock_Message->SetText(MessageText); goto 10
//     L_10: PlayAnimationForward(Display, 1.0f, false); goto 100
//     L_100: return
//   UMG_CapWarningMessage:
//     [50] TextBlock_Message->SetText(MessageText); PlayAnimationForward(Display, 1.0f, false); goto 140
//     L_10 / L_135(->10): PlayAnimationForward(Display, 1.0f, false); goto 140
//     L_140: return
#include "PBUIRecompCapFlagMessages.h"

#include "CommonTextBlock.h"
#include "Animation/WidgetAnimation.h"

void UUMG_EnemyTeamCapFlagMessage_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_UMG_EnemyTeamCapFlagMessage(50)
	ExecuteUbergraph_UMG_EnemyTeamCapFlagMessage(50);
}

void UUMG_EnemyTeamCapFlagMessage_C::ExecuteUbergraph_UMG_EnemyTeamCapFlagMessage(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 50:
		if (TextBlock_MEssage) TextBlock_MEssage->SetText(MessageText);
		// fallthrough (goto L_10)
	case 10:
		if (Display) PlayAnimationForward(Display, 1.0f, false);
		break;
	default:
		break;
	}
}

void UUMG_MyTeamCapFlagMessage_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_UMG_MyTeamCapFlagMessage(50)
	ExecuteUbergraph_UMG_MyTeamCapFlagMessage(50);
}

void UUMG_MyTeamCapFlagMessage_C::ExecuteUbergraph_UMG_MyTeamCapFlagMessage(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 50:
		if (TextBlock_Message) TextBlock_Message->SetText(MessageText);
		// fallthrough (goto L_10)
	case 10:
		if (Display) PlayAnimationForward(Display, 1.0f, false);
		break;
	default:
		break;
	}
}

void UUMG_NormalFlagMessage_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_UMG_NormalFlagMessage(50)
	ExecuteUbergraph_UMG_NormalFlagMessage(50);
}

void UUMG_NormalFlagMessage_C::ExecuteUbergraph_UMG_NormalFlagMessage(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 50:
		if (TextBlock_Message) TextBlock_Message->SetText(MessageText);
		// fallthrough (goto L_10)
	case 10:
		if (Display) PlayAnimationForward(Display, 1.0f, false);
		break;
	default:
		break;
	}
}

void UUMG_CapWarningMessage_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_UMG_CapWarningMessage(50): set text then play
	ExecuteUbergraph_UMG_CapWarningMessage(50);
}

void UUMG_CapWarningMessage_C::K2_PendingDesctruct()
{
	// BP K2_PendingDesctruct -> ExecuteUbergraph_UMG_CapWarningMessage(135) -> jump 10 (play only)
	ExecuteUbergraph_UMG_CapWarningMessage(135);
}

void UUMG_CapWarningMessage_C::ExecuteUbergraph_UMG_CapWarningMessage(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 50:
		if (TextBlock_Message) TextBlock_Message->SetText(MessageText);
		if (Display) PlayAnimationForward(Display, 1.0f, false);
		break;
	case 10:
	case 135:
		if (Display) PlayAnimationForward(Display, 1.0f, false);
		break;
	default:
		break;
	}
}
