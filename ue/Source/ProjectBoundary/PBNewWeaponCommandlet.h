#pragma once

#include "CoreMinimal.h"
#include "Commandlets/Commandlet.h"
#include "PBNewWeaponCommandlet.generated.h"

UCLASS()
class UPBNewWeaponCommandlet : public UCommandlet
{
	GENERATED_BODY()

public:
	UPBNewWeaponCommandlet();
	virtual int32 Main(const FString& Params) override;
};
