// F-stage start: reflection-loading smoke test for the 8 ported BP classes.
#pragma once

#include "CoreMinimal.h"
#include "Commandlets/Commandlet.h"
#include "PBGenerated.h"
#include "PBRecompSmokeCommandlet.generated.h"

UCLASS()
class UPBRecompSmokeCommandlet : public UCommandlet
{
	GENERATED_BODY()

public:
	UPBRecompSmokeCommandlet();
	virtual int32 Main(const FString& Params) override;
};

// round 24: smoke-only K2 receiver proving UPBWidget::UpdateMemberIcons -> FindFunction("K2_UpdateMemberIcons")
// -> ProcessEvent dispatch. The shipping receiver (GameEffect_BP_C) is not recompiled yet.
UCLASS()
class UPBRecompSmokeK2Widget : public UPBWidget
{
	GENERATED_BODY()

public:
	UFUNCTION()
	void K2_UpdateMemberIcons();

	int32 K2UpdateMemberIconsCalls = 0;
};
