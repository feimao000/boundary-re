// bp-b round43: shim parents for BP classes whose BP parent asset is not shipped in any pak
// (dangling import in the cooked child BP; UE falls back to UUserWidget at load time).
// bp-b owned - do not fold into PBGenerated.h (native-v2 territory); if native-v2 later
// restores a real native parent for one of these, delete the shim here and re-point.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PBBPParentShims.generated.h"

// PlayerHUD_BP_C parent "PBHUD" - no PBHUD asset exists in any paklist (UI/PlayerHUD_BP.uasset import).
UCLASS()
class UPBHUDShim : public UUserWidget
{
	GENERATED_BODY()
public:
};
