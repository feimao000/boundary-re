// bp-b (task-10): K2 rewrite of BP class UMG_DisplayActor_C.
#include "PBUIRecompDisplayActor.h"

#include "Components/Image.h"
#include "Engine/Texture2D.h"

void UUMG_DisplayActor_C::DisplayActorTexture(UTexture2D* InTexture)
{
	// K2: DisplayActorImage->SetBrushFromTexture(InTexture, true)
	if (DisplayActorImage && InTexture)
	{
		DisplayActorImage->SetBrushFromTexture(InTexture, true);
	}
}
