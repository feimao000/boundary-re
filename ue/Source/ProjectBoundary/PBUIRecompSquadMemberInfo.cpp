// bp-b (task-10): K2 rewrite of BP class UMG_SquadMemberInfo_C.
#include "PBUIRecompSquadMemberInfo.h"

void UUMG_SquadMemberInfo_C::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	// BP OnInitialized -> ExecuteUbergraph_UMG_SquadMemberInfo(10)
	ExecuteUbergraph_UMG_SquadMemberInfo(10);
}

void UUMG_SquadMemberInfo_C::NativePreConstruct()
{
	Super::NativePreConstruct();
	K2Node_Event_IsDesignTime = IsDesignTime();   // UWidget::IsDesignTime()
	// BP PreConstruct -> ExecuteUbergraph_UMG_SquadMemberInfo(15)
	ExecuteUbergraph_UMG_SquadMemberInfo(15);
}

void UUMG_SquadMemberInfo_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_UMG_SquadMemberInfo(20)
	ExecuteUbergraph_UMG_SquadMemberInfo(20);
}

void UUMG_SquadMemberInfo_C::ExecuteUbergraph_UMG_SquadMemberInfo(int32 EntryPoint)
{
	// BP ubergraph: computedjump EntryPoint; goto L_20; L_20: return  (no statements for any entry)
}
