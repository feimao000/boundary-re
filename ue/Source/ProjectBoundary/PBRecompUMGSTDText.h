// Minimal E-stage stand-in for BP widget class UMG_STD_Text_C.
// Only the one method used by KillerInfoShowDemo::UpdateContent is declared.
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompUMGSTDText.generated.h"

UCLASS()
class UUMG_STD_Text_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	// TODO(E): real body of UMG_STD_Text_C::UpdateText has not been reconstructed (BP class outside the 31-class set)
	void UpdateText(const FText& InText, bool ForceUpperCase);
};
