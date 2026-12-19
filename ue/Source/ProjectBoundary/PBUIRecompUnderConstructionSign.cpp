// bp-b (task-10): K2 rewrite of BP class UMG_UnderConstructionSign_C.
#include "PBUIRecompUnderConstructionSign.h"

#include "Components/Image.h"
#include "Engine/Texture2D.h"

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
		if (Slash && SlashTex) Slash->SetBrushFromTexture(SlashTex);
		break;
	default:
		break;
	}
}
