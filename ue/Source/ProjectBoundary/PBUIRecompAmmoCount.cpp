// bp-b (task-10): K2 rewrite of UMG_CrossHair_AmmoCount_C / UMG_Missile_Count_C.
#include "PBUIRecompAmmoCount.h"

#include "Components/Image.h"

void UUMG_CrossHair_AmmoCount_C::GiveAmmo()
{
	// K2: Image_1->SetBrush(AmmoOn)
	if (Image_1) Image_1->SetBrush(AmmoOn);
}

void UUMG_CrossHair_AmmoCount_C::UseAmmo()
{
	// K2: Image_1->SetBrush(AmmoOff)
	if (Image_1) Image_1->SetBrush(AmmoOff);
}

void UUMG_Missile_Count_C::GiveAmmo()
{
	// K2: Image_1->SetBrush(MslOn)
	if (Image_1) Image_1->SetBrush(MslOn);
}

void UUMG_Missile_Count_C::UseAmmo()
{
	// K2: Image_1->SetBrush(MslOff)
	if (Image_1) Image_1->SetBrush(MslOff);
}
