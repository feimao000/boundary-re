// bp-b (task-10): K2 rewrite of BP class UMG_UnderConstructionSign_C.
#include "PBUIRecompUnderConstructionSign.h"
#include "Misc/CoreMisc.h"   // IsRunningCommandlet (port: no Slate renderer in commandlet)

#include "Components/Image.h"
#include "Engine/Texture2D.h"

int32 GPBRecompUCSSlashCalls = 0;

void UUMG_UnderConstructionSign_C::NativePreConstruct()
{
	Super::NativePreConstruct();
	K2Node_Event_IsDesignTime = IsDesignTime();   // UWidget::IsDesignTime()
	// BP PreConstruct -> ExecuteUbergraph_UMG_UnderConstructionSign(10)
	ExecuteUbergraph_UMG_UnderConstructionSign(10);
}

void UUMG_UnderConstructionSign_C::ExecuteUbergraph_UMG_UnderConstructionSign(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
		// K2: Slash->SetBrushFromTexture(SlashTex)
		++GPBRecompUCSSlashCalls;
		if (Slash && SlashTex && !IsRunningCommandlet()) Slash->SetBrushFromTexture(SlashTex);
		break;
	default:
		break;
	}
}
