// bp-b (task-10): K2 rewrite of BP class UMG_LoadingMap_C.
#include "PBUIRecompLoadingMap.h"

#include "Components/WidgetSwitcher.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"

void UUMG_LoadingMap_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_UMG_LoadingMap(10)
	ExecuteUbergraph_UMG_LoadingMap(10);
}

void UUMG_LoadingMap_C::Rand()
{
	// BP Rand -> ExecuteUbergraph_UMG_LoadingMap(223) -> jump 86
	ExecuteUbergraph_UMG_LoadingMap(223);
}

void UUMG_LoadingMap_C::ExecuteUbergraph_UMG_LoadingMap(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
	{
		// K2 [10]: binddelegate "Rand" on self; K2_SetTimerDelegate(delegate, 1.5f, false, 0.0f, 0.0f)
		FTimerDynamicDelegate Delegate;
		Delegate.BindUFunction(this, FName(TEXT("Rand")));
		UKismetSystemLibrary::K2_SetTimerDelegate(Delegate, 1.5f, false, 0.0f, 0.0f);
		// K2 falls through from [33] into L_86
	}
	// fallthrough
	case 223:
		// K2 [86]: GetNumWidgets -> RandomInteger(N) -> SetActiveWidgetIndex(I)
		if (PBWidgetSwitcher_39)
		{
			const int32 Num = PBWidgetSwitcher_39->GetNumWidgets();
			const int32 Index = UKismetMathLibrary::RandomInteger(Num);
			PBWidgetSwitcher_39->SetActiveWidgetIndex(Index);
		}
		break;
	default:
		break;
	}
}
