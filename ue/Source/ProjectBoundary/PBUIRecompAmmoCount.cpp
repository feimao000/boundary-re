// bp-b (task-10): K2 rewrite of UMG_CrossHair_AmmoCount_C / UMG_Missile_Count_C.
#include "PBUIRecompAmmoCount.h"
#include "Misc/CoreMisc.h"   // IsRunningCommandlet (port: no Slate renderer in commandlet)

#include "Components/Image.h"

int32 GPBRecompAmmoCHGiveCalls = 0, GPBRecompAmmoCHUseCalls = 0;
int32 GPBRecompAmmoMslGiveCalls = 0, GPBRecompAmmoMslUseCalls = 0;

void UUMG_CrossHair_AmmoCount_C::GiveAmmo()
{
	// K2: Image_1->SetBrush(AmmoOn)
	++GPBRecompAmmoCHGiveCalls;
	if (Image_1 && !IsRunningCommandlet()) Image_1->SetBrush(AmmoOn);
}

void UUMG_CrossHair_AmmoCount_C::UseAmmo()
{
	// K2: Image_1->SetBrush(AmmoOff)
	++GPBRecompAmmoCHUseCalls;
	if (Image_1 && !IsRunningCommandlet()) Image_1->SetBrush(AmmoOff);
}

void UUMG_Missile_Count_C::GiveAmmo()
{
	// K2: Image_1->SetBrush(MslOn)
	++GPBRecompAmmoMslGiveCalls;
	if (Image_1 && !IsRunningCommandlet()) Image_1->SetBrush(MslOn);
}

void UUMG_Missile_Count_C::UseAmmo()
{
	// K2: Image_1->SetBrush(MslOff)
	++GPBRecompAmmoMslUseCalls;
	if (Image_1 && !IsRunningCommandlet()) Image_1->SetBrush(MslOff);
}
