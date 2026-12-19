// bp-b (task-10): K2 rewrite of BP class UMG_SquadMemberInfo_C
// (reliable asset: work/unpack_ui5/.../UI/MainMenu/Assignment/Squad/UMG_SquadMemberInfo.uasset).
// K2 ubergraph: every entry (10 OnInitialized / 15 PreConstruct / 20 Construct) goes straight to
// L_20 return: the graph is empty (widget layout/static bindings only).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompSquadMemberInfo.generated.h"

UCLASS()
class UUMG_SquadMemberInfo_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	bool K2Node_Event_IsDesignTime = false;

	virtual void NativeOnInitialized() override;
	virtual void NativePreConstruct() override;
	virtual void NativeConstruct() override;

	void ExecuteUbergraph_UMG_SquadMemberInfo(int32 EntryPoint);
};
