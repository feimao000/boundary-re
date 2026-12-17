// F-stage start: reflection-loading smoke test for the 8 ported BP classes.
#pragma once

#include "CoreMinimal.h"
#include "Commandlets/Commandlet.h"
#include "PBRecompSmokeCommandlet.generated.h"

UCLASS()
class UPBRecompSmokeCommandlet : public UCommandlet
{
	GENERATED_BODY()

public:
	UPBRecompSmokeCommandlet();
	virtual int32 Main(const FString& Params) override;
};
