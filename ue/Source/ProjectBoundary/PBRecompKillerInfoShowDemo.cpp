// E-stage port of BP class KillerInfoShowDemo (from K2 rewrite / SDK type map).
#include "PBRecompKillerInfoShowDemo.h"
#include "PBRecompUMGSTDText.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Kismet/KismetTextLibrary.h"
#include "Kismet/DataTableFunctionLibrary.h"
#include "Engine/DataTable.h"

// BP object constant obj(DT_CharacterDefinition) -> DataTable asset, not wired yet
static UDataTable* DT_CharacterDefinition = nullptr;

void UKillerInfoShowDemo_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_KillerInfoShowDemo(10)
	ExecuteUbergraph_KillerInfoShowDemo(10);
}

void UKillerInfoShowDemo_C::ExecuteUbergraph_KillerInfoShowDemo(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10: goto L_10;
	default: return;
	}
L_10:
	return;
}

void UKillerInfoShowDemo_C::UpdateContent(APBPlayerState* KillerPlayerState)
{
	bool CallFunc_IsValid_ReturnValue = false;
	FPBCharacterDefinitionRow CallFunc_GetDataTableRowFromName_OutRow;
	bool CallFunc_GetDataTableRowFromName_ReturnValue = false;
	FString CallFunc_GetPlayerName_ReturnValue;
	FText CallFunc_Conv_StringToText_ReturnValue;

	CallFunc_IsValid_ReturnValue = IsValid(KillerPlayerState);
	if (!(CallFunc_IsValid_ReturnValue)) goto L_345;
	CallFunc_GetPlayerName_ReturnValue = KillerPlayerState->GetPlayerName();
	CallFunc_Conv_StringToText_ReturnValue = UKismetTextLibrary::Conv_StringToText(CallFunc_GetPlayerName_ReturnValue);
	// BP guarantees UMG_STD_Text is its compiled sub-widget; the C++ port leaves it null until wired.
	if (UMG_STD_Text)
	{
		UMG_STD_Text->UpdateText(CallFunc_Conv_StringToText_ReturnValue, false);
	}
	CallFunc_GetDataTableRowFromName_ReturnValue = UDataTableFunctionLibrary::GetDataTableRowFromName(DT_CharacterDefinition, KillerPlayerState->PossessedCharacterId, CallFunc_GetDataTableRowFromName_OutRow);
	if (!(CallFunc_GetDataTableRowFromName_ReturnValue)) goto L_345;
	RoleIcon->SetBrushFromSoftTexture(CallFunc_GetDataTableRowFromName_OutRow.Description.SmallTexture, false);
L_345:
	return;
}
