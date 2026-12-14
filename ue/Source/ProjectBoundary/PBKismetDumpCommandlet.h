#pragma once

#include "CoreMinimal.h"
#include "Commandlets/Commandlet.h"
#include "PBKismetDumpCommandlet.generated.h"

UCLASS()
class UPBKismetDumpCommandlet : public UCommandlet
{
	GENERATED_BODY()

public:
	UPBKismetDumpCommandlet();
	virtual int32 Main(const FString& Params) override;
};
