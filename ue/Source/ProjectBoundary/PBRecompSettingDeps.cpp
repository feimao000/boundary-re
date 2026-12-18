// F deep-water: minimal port impls for PBRecompSettingDeps.h.
#include "PBRecompSettingDeps.h"

#include "Blueprint/UserWidget.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBRecompSettingDeps, Log, All);

void UCard_MainOption_C::BroadcastClicked()
{
	for (FScriptDelegate& D : Clicked)
	{
		if (D.IsBound()) D.ProcessDelegate<UObject>(nullptr);
	}
}

void UCard_MainOption_C::Selected()
{
	// TODO(F): Card_MainOption.uasset not extracted; BP Selected visual logic is a placeholder.
	UE_LOG(LogPBRecompSettingDeps, Log, TEXT("Card_MainOption_C::Selected (placeholder, asset not extracted)"));
}

void UCard_MainOption_C::Unselected()
{
	// TODO(F): Card_MainOption.uasset not extracted; placeholder.
	UE_LOG(LogPBRecompSettingDeps, Log, TEXT("Card_MainOption_C::Unselected (placeholder, asset not extracted)"));
}

void UUMG_Option_C::RefreshItemValue()
{
	// TODO(F): UMG_Option.uasset not extracted; placeholder.
	UE_LOG(LogPBRecompSettingDeps, Log, TEXT("UMG_Option_C::RefreshItemValue (placeholder, asset not extracted)"));
}

// smoke-visible call record (extern'd by PBRecompSmokeCommandlet.cpp)
int32 GPBRecompHitSoundFXCalls = 0;
uint8 GPBRecompLastHitZone = 0;

void UNormalFunctionLibrary_C::PlaySoundFXOnHitEnemy(EPBHitZone HitZone, UObject* __WorldContext)
{
	// TODO(F): NormalFunctionLibrary.uasset not extracted; record-only (no audio backend).
	++GPBRecompHitSoundFXCalls;
	GPBRecompLastHitZone = (uint8)HitZone;
	UE_LOG(LogPBRecompSettingDeps, Log, TEXT("NormalFunctionLibrary_C::PlaySoundFXOnHitEnemy zone=%d (record-only)"), (int32)HitZone);
}
