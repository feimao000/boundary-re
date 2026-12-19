// bp-b (task-10): K2 rewrite of BP class UMG_MatchMessage_C (full-only UI class; repak_content asset
// UI/InGameWidget/HUDMessage/UMG_MatchMessage.uasset). Parent = native UPBMatchMessageWidget.
// K2 ubergraph [10] (K2_AddMessage(MessageWidget, InLocation)):
//   switch (InLocation) { Top->MessageTopList; Bottom->MessageBottomList; Center->MessageCenterList }
//   UWrapBoxSlot* Slot = list->AddChildToWrapBox(MessageWidget);
//   Slot->SetHorizontalAlignment(HAlign_Center = 2); Slot->SetVerticalAlignment(VAlign_Center = 2);
// K2_AddMessage stores MessageWidget / InLocation in persistent frame vars then ExecuteUbergraph(10).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompMatchMessage.generated.h"

class UWrapBox;
class UUserWidget;

UCLASS()
class UUMG_MatchMessage_C : public UPBMatchMessageWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWrapBox* MessageTopList = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWrapBox* MessageBottomList = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWrapBox* MessageCenterList = nullptr;

	// BP persistent frame vars (K2_AddMessage event args)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUserWidget* K2Node_Event_MessageWidget = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 K2Node_Event_InLocation = 0;

	// BP function (plain C++ method: EPBMessageLocation is not a BlueprintType enum in PBGenerated.h)
	void K2_AddMessage(UUserWidget* MessageWidget, EPBMessageLocation InLocation);

	void ExecuteUbergraph_UMG_MatchMessage(int32 EntryPoint);
};
