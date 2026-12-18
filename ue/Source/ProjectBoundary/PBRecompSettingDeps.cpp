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
