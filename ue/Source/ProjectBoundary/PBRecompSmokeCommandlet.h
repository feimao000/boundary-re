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
	// round 30 (native task-11): receiver for UPBSettingWidget::CheckNeedToSave's InHoldEvent delegate
	// (native 0x16C9220 FScriptDelegate::ExecuteIfBound -> FindFunction -> ProcessEvent).
	UFUNCTION()
	void K2_SmokeHoldEvent();

	int32 K2UpdateMemberIconsCalls = 0;
	int32 K2SmokeHoldEventCalls = 0;
};

// round 25: smoke-only HUD receiver proving the MyPBHUD -> ProcessEvent("K2_StartKillCamera") branch of
// StartKillCamera's callback (the shipping receiver PlayerHUD_BP_C is not recompiled).
UCLASS()
class APBRecompSmokeKillCamHUD : public APBHUD
{
	GENERATED_BODY()

public:
	UFUNCTION()
	void K2_StartKillCamera();

	int32 K2StartKillCameraCalls = 0;
};

// round 26 (onconfirm): smoke-only callback receiver (UFUNCTION so FindFunction("K2_SmokeConfirm") hits),
// and a smoke-only PC subclass receiving the tail event NotifyOnConfirmMessageShowUp. The shipping BP
// method on APlayerController_BP_C is a plain C++ method (not a UFUNCTION) and its ubergraph 6624 would
// enter the known Slate ConfirmPage boundary, so the tail dispatch is proven on this test subclass.
UCLASS()
class UPBRecompSmokeConfirmReceiver : public UObject
{
	GENERATED_BODY()

public:
	UFUNCTION()
	void K2_SmokeConfirm(bool bConfirm);

	int32 Calls = 0;
	bool Last = false;
};

UCLASS()
class APBRecompSmokeConfirmPC : public APBPlayerController
{
	GENERATED_BODY()

public:
	UFUNCTION()
	void NotifyOnConfirmMessageShowUp(const FConfirmInfo& Info);

	int32 ShowCalls = 0;
	FConfirmInfo LastShow;
};

// round 27 (popup): smoke-only receiver for the PopUp 4th-argument FScriptDelegate (option index dispatch).
UCLASS()
class UPBRecompSmokePromptReceiver : public UObject
{
	GENERATED_BODY()

public:
	UFUNCTION()
	void K2_SmokePromptOption(int32 Index);

	int32 Calls = 0;
	int32 LastIndex = -1;
};
