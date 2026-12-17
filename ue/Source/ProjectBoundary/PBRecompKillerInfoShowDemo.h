// E-stage port of BP class KillerInfoShowDemo (from K2 rewrite / SDK type map).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompKillerInfoShowDemo.generated.h"

class UImage;
class UTextBlock;
class UUMG_STD_Text_C;

UCLASS()
class UKillerInfoShowDemo_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* MemberBGImage = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* Num = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* RoleIcon = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_STD_Text_C* UMG_STD_Text = nullptr;

	// BP event Construct -> native virtual hook (UUserWidget::Construct is a BlueprintImplementableEvent)
	virtual void NativeConstruct() override;

	void ExecuteUbergraph_KillerInfoShowDemo(int32 EntryPoint);
	void UpdateContent(APBPlayerState* KillerPlayerState);
};
