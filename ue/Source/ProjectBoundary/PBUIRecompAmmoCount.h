// bp-b (task-10): K2 rewrite of the ammo-count HUD widgets (full-only; repak_content assets):
//   UMG_CrossHair_AmmoCount_C : GiveAmmo() -> Image_1->SetBrush(AmmoOn);  UseAmmo() -> Image_1->SetBrush(AmmoOff)
//   UMG_Missile_Count_C       : GiveAmmo() -> Image_1->SetBrush(MslOn);   UseAmmo() -> Image_1->SetBrush(MslOff)
// Both scripted UFunctions only (no ubergraph).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompAmmoCount.generated.h"

class UImage;

UCLASS()
class UUMG_CrossHair_AmmoCount_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* Image_1 = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSlateBrush AmmoOn;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSlateBrush AmmoOff;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void GiveAmmo();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void UseAmmo();
};

UCLASS()
class UUMG_Missile_Count_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* Image_1 = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSlateBrush MslOn;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSlateBrush MslOff;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void GiveAmmo();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void UseAmmo();
};
