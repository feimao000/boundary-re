// bp-b (task-10): K2 rewrite of BP class UMG_CollectiveInfo1_C
// (reliable asset: work/unpack_ui5/.../UI/MainMenu/Customize/RoleCustomize/UMG_CollectiveInfo1.uasset).
// K2 ubergraph:
//   [81] PlayAnimation(Flash, 0.0f, 0, Forward, 1.0f, false); goto 10
//   L_10: Coins->SetColorAndOpacity(FLinearColor(0.013702, 0.068478, 0.177888, 1.0f)); goto 133
//   L_133: return
// PreConstruct -> ExecuteUbergraph(81).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompCollectiveInfo1.generated.h"

class UImage;
class UWidgetAnimation;

UCLASS()
class UUMG_CollectiveInfo1_C : public UPBWeaponInfoWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* Coins = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Flash = nullptr;

	bool K2Node_Event_IsDesignTime = false;

	virtual void NativePreConstruct() override;
	void ExecuteUbergraph_UMG_CollectiveInfo1(int32 EntryPoint);
};
