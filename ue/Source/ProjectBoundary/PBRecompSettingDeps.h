// F deep-water: minimal ports of BP classes that UUMG_SettingPageBase_C depends on.
// Their own widget BP assets (Card_MainOption, UMG_Option) are NOT extracted yet, so only
// the surface the ported classes touch is declared here; the rest of their BP logic stays
// unrestored (documented in k2-estage-progress.md).  UMG_MainMenuLayout needs no port: the
// native UPBMainMenuLayout already carries the three stack fields.
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompSettingDeps.generated.h"

// BP Card_MainOption_C: the selectable sub-page card used by the settings pages.
UCLASS()
class UCard_MainOption_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	// BP multicast Clicked — approximated as TArray<FScriptDelegate> (same as Card_ConfirmPage)
	TArray<FScriptDelegate> Clicked;

	void BroadcastClicked();

	// BP logic lives in the (not yet extracted) Card_MainOption asset; placeholder bodies.
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Selected();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Unselected();
};

// BP UMG_Option_C: one settings option row (ResetOption target).
UCLASS()
class UUMG_Option_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 OptionType = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName OptionName;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void RefreshItemValue(); // placeholder (asset not extracted)
};

// BP NormalFunctionLibrary_C: hit/kill sound-FX helper used by the hit-target feedback fork.
// (BP asset not extracted; record-only impl in PBRecompSettingDeps.cpp - no audio backend)
UCLASS()
class UNormalFunctionLibrary_C : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Sound")
	static void PlaySoundFXOnHitEnemy(EPBHitZone HitZone, UObject* __WorldContext);
};

