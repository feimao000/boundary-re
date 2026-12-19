// bp-b (task-10): K2 rewrite of BP class UMG_MVPInfo_C.
#include "PBUIRecompMVPInfo.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"

void UUMG_MVPInfo_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_UMG_MVPInfo(15)
	ExecuteUbergraph_UMG_MVPInfo(15);
}

void UUMG_MVPInfo_C::ExecuteUbergraph_UMG_MVPInfo(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 15:
		// K2 [15]: 3 soft-texture brushes
		if (Image_Card) Image_Card->SetBrushFromSoftTexture(PlayerCard, false);
		if (Image_CharacterIcon) Image_CharacterIcon->SetBrushFromSoftTexture(CharacterTexture, false);
		if (Image_DogTag) Image_DogTag->SetBrushFromSoftTexture(PlayerDogTag, false);
		// K2 L_159: 3 texts
		if (TextBlock_CharcherName) TextBlock_CharcherName->SetText(CharacterNameText);
		if (TextBlock_PlayerName) TextBlock_PlayerName->SetText(PlayerNameText);
		if (TextBlock_Score) TextBlock_Score->SetText(PlayerScoreText);
		break;
	default:
		break;
	}
}
