#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Subsystems/WorldSubsystem.h"
#include "TimerManager.h"
#include "PBRecompGES.generated.h"

struct FPBGESMessage;
class UGESEventManager;

UENUM(BlueprintType)
enum class EGESEventRole : uint8
{
	Local,
	Simulated,
	Server
};

UENUM(BlueprintType)
enum class EGESEventMatch : uint8
{
	ExactMatch,
	IncludeChildren
};

FGameplayTag PBRecompGESTag(const TCHAR* Name);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPBGESMessageReceived, UObject*, ProxyObject);

// 创建、绑定、激活分开，避免在监听者绑定前丢失第一次回调。
UCLASS(BlueprintType)
class UGESAsyncAction_ListenForGameplayEvent : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintAssignable, Category="GES")
	FPBGESMessageReceived OnMessageReceived;

	UPROPERTY(BlueprintReadOnly, Category="GES")
	FGameplayTag EventName;

	UPROPERTY(BlueprintReadOnly, Category="GES")
	bool bListenToLocal = false;

	UPROPERTY(BlueprintReadOnly, Category="GES")
	bool bListenToSimulated = false;

	UPROPERTY(BlueprintReadOnly, Category="GES")
	bool bListenToServer = false;

	UPROPERTY(BlueprintReadOnly, Category="GES")
	bool bOnlyTriggerOnce = false;

	// -1 为不限次数，否则为剩余次数。
	UPROPERTY(BlueprintReadOnly, Category="GES")
	int32 NumTrigger = 0;

	static UGESAsyncAction_ListenForGameplayEvent* ListenForGameplayEvent(
		UObject* Context, const FGameplayTag& Tag, bool bOnce);

	static UGESAsyncAction_ListenForGameplayEvent* ListenForGameplayEvent(
		UObject* Context, const FGameplayTag& Tag, bool bLocal, bool bSimulated, bool bServer,
		UObject* SourceFilter, float TimeoutSeconds, int32 MaxTriggers, EGESEventMatch Match);

	UFUNCTION(BlueprintCallable, Category="GES", meta=(WorldContext="Context", DisplayName="Create Gameplay Event Listener"))
	static UGESAsyncAction_ListenForGameplayEvent* CreateListener(
		UObject* Context, FGameplayTag Tag, bool bLocal, bool bSimulated, bool bServer,
		UObject* SourceFilter, float TimeoutSeconds, int32 MaxTriggers, EGESEventMatch Match);

	UFUNCTION(BlueprintCallable, Category="GES")
	void Activate();

	UFUNCTION(BlueprintCallable, Category="GES")
	void Cancel();

	UFUNCTION(BlueprintPure, Category="GES")
	bool IsActive() const;

	UFUNCTION(BlueprintPure, Category="GES")
	FGameplayTag GetReceivedTag() const;

	UFUNCTION(BlueprintPure, Category="GES")
	EGESEventRole GetReceivedRole() const;

	UFUNCTION(BlueprintPure, Category="GES")
	UObject* GetSource() const;

	UFUNCTION(BlueprintPure, Category="GES")
	bool GetIntPayload(int32& OutPayload) const;

	bool GetPayload(int32& OutPayload) const { return GetIntPayload(OutPayload); }

	template<typename T>
	bool GetPayload(T& OutPayload) const
	{
		OutPayload = T{};
		return CopyPayload(T::StaticStruct(), &OutPayload);
	}

	static void AddReferencedObjects(UObject* InThis, FReferenceCollector& Collector);

private:
	friend class UGESEventManager;
	bool CopyPayload(UScriptStruct* Type, void* OutPayload) const;
	void Receive(const TSharedPtr<FPBGESMessage>& Message);
	bool HasLiveContext() const;

	TWeakObjectPtr<UGESEventManager> Manager;
	TWeakObjectPtr<UObject> OwnerContext;
	TWeakObjectPtr<UObject> Filter;
	bool bFilterBySource = false;
	bool bRegistered = false;
	bool bFinished = false;
	EGESEventMatch MatchPolicy = EGESEventMatch::ExactMatch;
	float Timeout = 0.f;
	FTimerHandle Expiry;
	// 嵌套广播后恢复外层回调正在读取的载荷。
	TArray<TSharedPtr<FPBGESMessage>> Frames;
	int32 Depth = 0;
};

// 每个世界单独保活激活中的代理。角色只是筛选条件，不是网络 RPC。
UCLASS()
class UGESEventManager : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category="GES", meta=(WorldContext="Context", DisplayName="Broadcast Gameplay Event"))
	static int32 K2_BroadcastEvent(UObject* Context, FGameplayTag Tag, EGESEventRole Role,
		int32 Payload, UObject* Source = nullptr);

	// 旧调用的类型名仅为说明；身份验证依赖实际的 UScriptStruct，不凭字符串强转。
	template<typename T>
	static int32 BroadcastGameplayEventPayload(UObject* Context, const FGameplayTag& Tag,
		EGESEventRole Role, const T& Payload, const TCHAR* /*TypeName*/ = nullptr, UObject* Source = nullptr)
	{
		return Broadcast(Context, Tag, Role, Source, T::StaticStruct(), &Payload, 0);
	}

private:
	friend class UGESAsyncAction_ListenForGameplayEvent;
	static UGESEventManager* Resolve(UObject* Context);
	static int32 Broadcast(UObject* Context, const FGameplayTag& Tag, EGESEventRole Role,
		UObject* Source, UScriptStruct* Type, const void* Data, int32 Value);

	UPROPERTY(Transient)
	TArray<UGESAsyncAction_ListenForGameplayEvent*> Listeners;

	int32 BroadcastDepth = 0;
	bool bShuttingDown = false;
};

UCLASS()
class UPBRecompGESProbe : public UObject
{
	GENERATED_BODY()
public:
	UFUNCTION()
	void PBProbeGESHandler(UObject* ProxyObject);

	int32 HandlerCalls = 0;
	FName LastTagName;
	TWeakObjectPtr<UGESAsyncAction_ListenForGameplayEvent> LastProxy;
#if WITH_DEV_AUTOMATION_TESTS
	TFunction<void(UGESAsyncAction_ListenForGameplayEvent*)> OnProbe;
#endif
};
