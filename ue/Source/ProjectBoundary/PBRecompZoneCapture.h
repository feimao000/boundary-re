// PBRecompZoneCapture.h -- round45 smoke probe receivers for the zone capture events.
#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "PBGenerated.h"
#include "PBRecompZoneCapture.generated.h"

UCLASS()
class UPBZoneCaptureProbe : public UObject
{
	GENERATED_BODY()
public:
	UFUNCTION()
	void OnActiveCapturableZone(class APBCapturableZoneV2* InZone, bool bIsActive)
	{
		++ActiveCalls;
		LastZone = InZone;
		LastActive = bIsActive;
	}

	UFUNCTION()
	void OnUpdateZoneStatus(class APBCapturableZoneV2* InZone)
	{
		++StatusCalls;
		LastStatusZone = InZone;
	}

	UFUNCTION()
	void OnCampIDChanged(int32 NewCampID)
	{
		++CampChangedCalls;
		LastCampID = NewCampID;
	}

	int32 ActiveCalls = 0;
	int32 StatusCalls = 0;
	int32 CampChangedCalls = 0;
	bool LastActive = false;
	int32 LastCampID = -1;
	TWeakObjectPtr<class APBCapturableZoneV2> LastZone;
	TWeakObjectPtr<class APBCapturableZoneV2> LastStatusZone;
};
