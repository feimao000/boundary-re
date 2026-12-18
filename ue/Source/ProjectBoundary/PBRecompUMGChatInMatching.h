// E-stage port of BP class UMG_Chat_InMatching_C (from K2 rewrite / SDK type map).
// Replaces the empty stub in PBRecompStubs.h (removed there).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompUMGChatInMatching.generated.h"

UCLASS()
class UUMG_Chat_InMatching_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	// BP persistent frame var (written by OnStateNameChange, read by the ubergraph)
	FName K2Node_CustomEvent_StateName;

	virtual void NativeConstruct() override;

	void ExecuteUbergraph_UMG_Chat_InMatching(int32 EntryPoint);

	UFUNCTION(BlueprintCallable, Category="PBRecomp")
	void OnStateNameChange(FName StateName);
};
