// bp-b (task-10): K2 rewrite of BP class UMG_DisplayActor_C.
#include "PBUIRecompDisplayActor.h"
#include "Misc/CoreMisc.h"   // IsRunningCommandlet (port: no Slate renderer in commandlet)

#include "Components/Image.h"
#include "Engine/Texture2D.h"

int32 GPBRecompDisplayActorTexCalls = 0;

void UUMG_DisplayActor_C::DisplayActorTexture(UTexture2D* InTexture)
{
	// K2: DisplayActorImage->SetBrushFromTexture(InTexture, true)
	if (DisplayActorImage && InTexture)
	{
		++GPBRecompDisplayActorTexCalls;
		if (!IsRunningCommandlet()) DisplayActorImage->SetBrushFromTexture(InTexture, true);
	}
}
