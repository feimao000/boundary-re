// F deep-water port of BP class UMG_InGameUI_HitTargetFeedbackFork_C (K2 bytecode restored;
// replaces PBRecompStubs stub).  SDK: UUMG_InGameUI_HitTargetFeedbackFork_C : UPBUserWidget.
// Entry map (ubergraph PC -> semantics):
//   15   ArmorDestoryHandle -> HitArmot()
//   30   ArmorDestroy gameplay-event message path -> jump 15
//   240  KillEnemy gameplay-event message path -> GetPayload -> ClientKilltagertHandle
//   397  register both local gameplay-event listeners
//   859  Tick: any hit/kill anim playing -> FindSightMesh + UpdateLocation + PlayHitEnemyAnim
//   1115 HitEnemy  -> PlayHitEnemyAnim()
//   1130 KillEnemy -> FOCKMID texture[2] + StopFeedBackAnimation + PlayAnimation(AnimKillColorTrans)
//   1135 HitArmot  -> PlayAnimation(AnimHitFeedback_Armor) + PlaySoundFXOnHitEnemy(13)
//   1222 OnInitialized: bind OnClientInstigatedAnyDamage_Event on owning PBPlayerController -> jump 397
//   1390 OnClientInstigatedAnyDamage_Event -> HitTargetHandle(AttachInfo)
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompUMGHitTargetFeedbackFork.generated.h"

class UImage;
class UMaterialInterface;
class UMaterialInstanceDynamic;
class UMeshComponent;
class UTexture2D;
class UWidgetAnimation;
class APBCharacter;
class UGESAsyncAction_ListenForGameplayEvent;

UCLASS()
class UUMG_InGameUI_HitTargetFeedbackFork_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	// ---- BP sub-widgets (null until wired) ----
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* HitArmorImage = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* HitFeedback = nullptr;

	// ---- BP members ----
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<UTexture2D*> FockTextures;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* MAT_UI_HUD_Hitfeedback_Inst = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInstanceDynamic* FOCKMID = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentDamage = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APBCharacter* CurrentPawn = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMeshComponent* Sight1PMesh = nullptr;

	// BP weapon-class references used by FindSightMesh's class-equality checks
	// (SDK types WP_GSW_LP_C / WP_GSW_MSP_C - widget-BP weapon classes not ported)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<APBWeapon> WP_GSW_LP_C = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<APBWeapon> WP_GSW_MSP_C = nullptr;

	// ---- BP animations ----
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* AnimHitFeedback = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* AnimHitFeedback_Armor = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* AnimKillColorTrans = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* SpawnKillLock = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* SpawnKillLock_Tom = nullptr;

	// persistent frame vars (custom-event arguments, BP style)
	FGeometry K2Node_Event_MyGeometry;
	float K2Node_Event_InDeltaTime = 0.0f;
	FPBEventAttackDetailInfo K2Node_CustomEvent_AttachInfo;

	// ---- BP functions ----
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void HitTargetHandle(float Damage, bool KillShot, bool HeadShot, bool ArmorShot);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Hit_Target_Handle(const FPBEventAttackDetailInfo& AttackInfo);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void HitEnemy();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void HitArmot();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void KillEnemy();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ArmorDestoryHandle();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ClientKilltagertHandle(const FPBEventAttackDetailInfo& AttackInfo);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ClientKillSound();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void FindSightMesh();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void PlayHitEnemyAnim();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void StopFeedBackAnimation();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void UpdateHitDamageTemp(float InDamage);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void UpdateHitForkMaterialSize();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SetTexByDamage(float InDamage);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void UpdateLocation(const FGeometry& Geometry);

	// BP BndEvt: PBPlayerController::OnClientInstigatedAnyDamage multicast listener
	UFUNCTION()
	void OnClientInstigatedAnyDamage_Event(const FPBEventAttackDetailInfo& AttachInfo);

	// 回调只接受当前挂载的代理，旧代理的延迟通知不得落到新订阅。
	UFUNCTION()
	void OnMessageReceived_KillEnemy(UObject* ProxyObject);

	UFUNCTION()
	void OnMessageReceived_ArmorDestroy(UObject* ProxyObject);

	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	void ExecuteUbergraph_UMG_InGameUI_HitTargetFeedbackFork(int32 EntryPoint);

private:
	UPROPERTY(Transient)
	UGESAsyncAction_ListenForGameplayEvent* KillEnemyListener = nullptr;

	UPROPERTY(Transient)
	UGESAsyncAction_ListenForGameplayEvent* ArmorDestroyListener = nullptr;

	void CancelGameplayListeners();
};
