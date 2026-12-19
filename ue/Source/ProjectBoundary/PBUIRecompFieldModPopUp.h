// bp-b (task-10): K2 rewrite of BP class UMG_FieldModPopUp_C
// (reliable asset: work/unpack_ui5/.../UI/InGameWidget/FieldMod/Utility/UMG_FieldModPopUp.uasset).
// K2 ubergraph: [10] SetVisibility(2 = Hidden); [16] goto 36; [31] goto 10; L_36: return.
// K2_HideTip -> ExecuteUbergraph(31).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompFieldModPopUp.generated.h"

UCLASS()
class UUMG_FieldModPopUp_C : public UPBPreOrderFailTipWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void K2_HideTip();

	void ExecuteUbergraph_UMG_FieldModPopUp(int32 EntryPoint);
};
