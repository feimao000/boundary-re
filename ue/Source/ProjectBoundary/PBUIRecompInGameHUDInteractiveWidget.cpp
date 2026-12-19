// bp-b (task-10): K2 rewrite of BP class UMG_InGameHUD_InteractiveWidget_C.
// K2 ubergraph:
//   L_10: PC := GetPlayerController(self, 0);
//         Casted := dyncast<PBPlayerController>(PC); bSuccess := Casted != null;
//         ifnot bSuccess goto 125; goto 125;
//   L_125: return
// Tick: K2Node_Event_MyGeometry := MyGeometry; K2Node_Event_InDeltaTime := InDeltaTime;
//       ExecuteUbergraph(120) -> jump 10.
// The cast result is never consumed by the graph (no side effects in the BP).
#include "PBUIRecompInGameHUDInteractiveWidget.h"

#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

void UUMG_InGameHUD_InteractiveWidget_C::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	K2Node_Event_MyGeometry = MyGeometry;
	K2Node_Event_InDeltaTime = InDeltaTime;
	ExecuteUbergraph_UMG_InGameHUD_InteractiveWidget(120);
}

void UUMG_InGameHUD_InteractiveWidget_C::ExecuteUbergraph_UMG_InGameHUD_InteractiveWidget(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
	case 120:
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
		// The BP dynamic cast to PBPlayerController exists but its success flag is not read before the
		// shared return at L_125. Keep the lookup (observable through GetPlayerController) and the cast.
		(void)Cast<APBPlayerController>(PC);
		break;
	}
	default:
		break;
	}
}

void UUMG_InGameHUD_InteractiveWidget_C::RefreshTips()
{
	// BP RefreshTips: return; (empty body)
}
