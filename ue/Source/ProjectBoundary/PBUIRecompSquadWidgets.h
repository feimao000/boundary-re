// bp-b (task-10): K2 rewrite of the "Squad" widget family (reliable assets under
// work/unpack_ui5/.../UI/MainMenu/...):
//   UMG_SquadHeader_C             (MainMenu/Armory/Squad/UMG_SquadHeader.uasset)
//   UMG_SquadShortInfoInArmory_C  (MainMenu/Armory/Squad/UMG_SquadShortInfoInArmory.uasset)
//   UMG_SquadShortInfoInAssignment_C (MainMenu/Assignment/Squad/UMG_SquadShortInfoInAssignment.uasset)
//   UMG_OtherJointSquad_C         (MainMenu/Assignment/Squad/UMG_OtherJointSquad.uasset)
//   UMG_SquadSearchList_C         (MainMenu/Assignment/Squad/UMG_SquadSearchList.uasset)
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompSquadWidgets.generated.h"

class UImage;
class UTextBlock;

// K2: PreConstruct -> 81 -> jump 10: Image_2->SetColorAndOpacity(FLinearColor(0.013702,0.068478,0.177888,1));
//     UpdateCurrentCoPlayerNum(InText): CurrentMemberNumber->SetText(InText).
UCLASS()
class UUMG_SquadHeader_C : public UPBSquadWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* Image_2 = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* CurrentMemberNumber = nullptr;

	// BP persistent frame var (PreConstruct event)
	bool K2Node_Event_IsDesignTime = false;

	virtual void NativePreConstruct() override;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void UpdateCurrentCoPlayerNum(const FText& InText);

	void ExecuteUbergraph_UMG_SquadHeader(int32 EntryPoint);
};

// K2: K2_SetSquadMember -> ubergraph(10): UMG_SquadHeader->UpdateCurrentCoPlayerNum(SquadUI.CurrentMemberCountText).
UCLASS()
class UUMG_SquadShortInfoInArmory_C : public UPBSquadWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_SquadHeader_C* UMG_SquadHeader = nullptr;

	// BP variable "SquadUI" (struct FPBSquad_UI in PBGenerated.h; not BlueprintType there, so this is
	// a plain C++ member - UHT rejects a BlueprintReadWrite UPROPERTY of a non-BlueprintType struct).
	FPBSquad_UI SquadUI;

	// BP sibling widgets (their own BP classes are not ported yet -> base widget pointers)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUserWidget* UMG_Party_Widget = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUserWidget* UMG_UnderConstructionSign = nullptr;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void K2_SetSquadMember();

	void ExecuteUbergraph_UMG_SquadShortInfoInArmory(int32 EntryPoint);
};

UCLASS()
class UUMG_SquadShortInfoInAssignment_C : public UPBSquadWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_SquadHeader_C* UMG_SquadHeader = nullptr;

	// BP variable "SquadUI" (struct FPBSquad_UI; plain C++ member - see Armory class comment)
	FPBSquad_UI SquadUI;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUserWidget* UMG_Party_Widget = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUserWidget* UMG_UnderConstructionSign = nullptr;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void K2_SetSquadMember();

	void ExecuteUbergraph_UMG_SquadShortInfoInAssignment(int32 EntryPoint);
};

// K2: PreConstruct -> ubergraph(10) -> return (no-op graph).
UCLASS()
class UUMG_OtherJointSquad_C : public UPBSquadWidget
{
	GENERATED_BODY()

public:
	bool K2Node_Event_IsDesignTime = false;

	virtual void NativePreConstruct() override;
	void ExecuteUbergraph_UMG_OtherJointSquad(int32 EntryPoint);
};

// K2: PlaySearchingAnim -> ubergraph(10) -> return (no-op graph).
UCLASS()
class UUMG_SquadSearchList_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void PlaySearchingAnim();

	void ExecuteUbergraph_UMG_SquadSearchList(int32 EntryPoint);
};
