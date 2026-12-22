#include "PBRecompGES.h"

#include "Engine/World.h"
#include "UObject/StrongObjectPtr.h"
#include "UObject/StructOnScope.h"

int32 GPBRecompGESListenCalls = 0;
int32 GPBRecompGESActivateCalls = 0;
int32 GPBRecompGESPayloadCalls = 0;
int32 GPBRecompGESBroadcastCalls = 0;
int32 GPBRecompGESDeliverCalls = 0;
int32 GPBRecompGESRegisterCalls = 0;

struct FPBGESMessage
{
	FGameplayTag Tag;
	EGESEventRole Role = EGESEventRole::Local;
	TWeakObjectPtr<UObject> Source;
	int32 Integer = 0;
	UScriptStruct* Type = nullptr;
	TSharedPtr<FStructOnScope> Data;
};

FGameplayTag PBRecompGESTag(const TCHAR* Name)
{
	return Name && *Name ? FGameplayTag::RequestGameplayTag(FName(Name), false) : FGameplayTag();
}

UGESEventManager* UGESEventManager::Resolve(UObject* Context)
{
	if (!IsInGameThread() || !IsValid(Context)) return nullptr;
	UWorld* World = Context->GetWorld();
	if (!IsValid(World)) return nullptr;
	auto* Manager = World->GetSubsystem<UGESEventManager>();
	return IsValid(Manager) && !Manager->bShuttingDown ? Manager : nullptr;
}

UGESAsyncAction_ListenForGameplayEvent* UGESAsyncAction_ListenForGameplayEvent::ListenForGameplayEvent(
	UObject* Context, const FGameplayTag& Tag, bool bOnce)
{
	return CreateListener(Context, Tag, true, true, true, nullptr, 0.f, bOnce ? 1 : -1, EGESEventMatch::ExactMatch);
}

UGESAsyncAction_ListenForGameplayEvent* UGESAsyncAction_ListenForGameplayEvent::ListenForGameplayEvent(
	UObject* Context, const FGameplayTag& Tag, bool bLocal, bool bSimulated, bool bServer,
	UObject* SourceFilter, float TimeoutSeconds, int32 MaxTriggers, EGESEventMatch Match)
{
	return CreateListener(Context, Tag, bLocal, bSimulated, bServer, SourceFilter, TimeoutSeconds, MaxTriggers, Match);
}

UGESAsyncAction_ListenForGameplayEvent* UGESAsyncAction_ListenForGameplayEvent::CreateListener(
	UObject* Context, FGameplayTag Tag, bool bLocal, bool bSimulated, bool bServer,
	UObject* SourceFilter, float TimeoutSeconds, int32 MaxTriggers, EGESEventMatch Match)
{
	UGESEventManager* Bus = UGESEventManager::Resolve(Context);
	if (!Bus || !Tag.IsValid() || !(bLocal || bSimulated || bServer)
		|| (SourceFilter && !IsValid(SourceFilter)) || !FMath::IsFinite(TimeoutSeconds) || TimeoutSeconds < 0.f
		|| (MaxTriggers != -1 && MaxTriggers <= 0)
		|| (Match != EGESEventMatch::ExactMatch && Match != EGESEventMatch::IncludeChildren))
		return nullptr;

	++GPBRecompGESListenCalls;
	auto* Proxy = NewObject<UGESAsyncAction_ListenForGameplayEvent>(Bus);
	Proxy->Manager = Bus;
	Proxy->OwnerContext = Context;
	Proxy->EventName = Tag;
	Proxy->bListenToLocal = bLocal;
	Proxy->bListenToSimulated = bSimulated;
	Proxy->bListenToServer = bServer;
	Proxy->bOnlyTriggerOnce = MaxTriggers == 1;
	Proxy->NumTrigger = MaxTriggers;
	Proxy->Filter = SourceFilter;
	Proxy->bFilterBySource = SourceFilter != nullptr;
	Proxy->Timeout = TimeoutSeconds;
	Proxy->MatchPolicy = Match;
	return Proxy;
}

bool UGESAsyncAction_ListenForGameplayEvent::HasLiveContext() const
{
	return Manager.IsValid() && !Manager->bShuttingDown && OwnerContext.IsValid()
		&& OwnerContext->GetWorld() == Manager->GetWorld() && (!bFilterBySource || Filter.IsValid());
}

bool UGESAsyncAction_ListenForGameplayEvent::IsActive() const
{
	return bRegistered && HasLiveContext();
}

void UGESAsyncAction_ListenForGameplayEvent::Activate()
{
	if (!IsInGameThread() || bRegistered || bFinished || !HasLiveContext()) return;
	++GPBRecompGESActivateCalls;
	Manager->Listeners.Add(this);
	bRegistered = true;
	++GPBRecompGESRegisterCalls;
	if (Timeout > 0.f)
	{
		Manager->GetWorld()->GetTimerManager().SetTimer(Expiry, this,
			&UGESAsyncAction_ListenForGameplayEvent::Cancel, Timeout, false);
	}
}

void UGESAsyncAction_ListenForGameplayEvent::Cancel()
{
	if (!IsInGameThread() || bFinished) return;
	bFinished = true;
	bRegistered = false;
	if (UGESEventManager* Bus = Manager.Get())
	{
		Bus->Listeners.RemoveSingle(this);
		if (Expiry.IsValid() && Bus->GetWorld())
			Bus->GetWorld()->GetTimerManager().ClearTimer(Expiry);
	}
}

void UGESEventManager::Deinitialize()
{
	bShuttingDown = true;
	auto Active = MoveTemp(Listeners);
	for (auto* Proxy : Active)
	{
		if (IsValid(Proxy)) Proxy->Cancel();
	}
	Super::Deinitialize();
}

int32 UGESEventManager::K2_BroadcastEvent(UObject* Context, FGameplayTag Tag, EGESEventRole Role,
	int32 Payload, UObject* Source)
{
	return Broadcast(Context, Tag, Role, Source, nullptr, nullptr, Payload);
}

int32 UGESEventManager::Broadcast(UObject* Context, const FGameplayTag& Tag, EGESEventRole Role,
	UObject* Source, UScriptStruct* Type, const void* Data, int32 Value)
{
	UGESEventManager* Bus = Resolve(Context);
	if (!Bus || !Tag.IsValid() || (Source && !IsValid(Source))) return 0;
	// 错误的互相转发不应耗尽游戏线程栈。每个世界单独计数。
	if (Bus->BroadcastDepth >= 32) return 0;
	TGuardValue<int32> DepthGuard(Bus->BroadcastDepth, Bus->BroadcastDepth + 1);
	++GPBRecompGESBroadcastCalls;
	TSharedPtr<FPBGESMessage> Message = MakeShared<FPBGESMessage>();
	Message->Tag = Tag;
	Message->Role = Role;
	Message->Source = Source;
	Message->Integer = Value;
	if (Type)
	{
		Message->Type = Type;
		Message->Data = MakeShared<FStructOnScope>(Type);
		Type->CopyScriptStruct(Message->Data->GetStructMemory(), Data);
	}

	// 同步快照：回调新增的监听从下一次广播开始；已撤销的监听立即失效。
	using FGESListener = UGESAsyncAction_ListenForGameplayEvent;
	TArray<TWeakObjectPtr<FGESListener>> Snapshot;
	Snapshot.Reserve(Bus->Listeners.Num());
	for (FGESListener* Listener : Bus->Listeners) Snapshot.Add(TWeakObjectPtr<FGESListener>(Listener));
	int32 Delivered = 0;
	for (const auto& Weak : Snapshot)
	{
		FGESListener* Listener = Weak.Get();
		if (!Listener) continue;
		if (!Listener->IsActive())
		{
			Listener->Cancel();
			continue;
		}
		const bool bRole = (Role == EGESEventRole::Local && Listener->bListenToLocal)
			|| (Role == EGESEventRole::Simulated && Listener->bListenToSimulated)
			|| (Role == EGESEventRole::Server && Listener->bListenToServer);
		if (!bRole || (Listener->bFilterBySource && Listener->Filter.Get() != Source)) continue;
		const bool bMatch = Listener->MatchPolicy == EGESEventMatch::ExactMatch
			? Message->Tag == Listener->EventName : Message->Tag.MatchesTag(Listener->EventName);
		if (!bMatch) continue;
		Listener->Receive(Message);
		++Delivered;
	}
	return Delivered;
}

void UGESAsyncAction_ListenForGameplayEvent::Receive(const TSharedPtr<FPBGESMessage>& Message)
{
	TStrongObjectPtr<UGESAsyncAction_ListenForGameplayEvent> Guard(this);
	// 先消耗次数，再进入用户代码。一次性监听不能被自己的嵌套广播再次触发。
	if (NumTrigger > 0 && --NumTrigger == 0) Cancel();
	if (Depth == 0) Frames.Reset();
	Frames.Add(Message);
	++Depth;
	++GPBRecompGESDeliverCalls;
	OnMessageReceived.Broadcast(this);
	if (--Depth > 0) Frames.Pop(false);
}

void UGESAsyncAction_ListenForGameplayEvent::AddReferencedObjects(UObject* InThis, FReferenceCollector& Collector)
{
	auto* Proxy = static_cast<UGESAsyncAction_ListenForGameplayEvent*>(InThis);
	// FStructOnScope 不属于 UPROPERTY，显式遍历每一层载荷中的对象引用。
	for (const auto& Frame : Proxy->Frames)
	{
		if (!Frame->Type) continue;
		Collector.AddReferencedObject(Frame->Type);
		if (Frame->Type) Frame->Type->SerializeBin(Collector.GetVerySlowReferenceCollectorArchive(),
			Frame->Data->GetStructMemory());
	}
	Super::AddReferencedObjects(InThis, Collector);
}

bool UGESAsyncAction_ListenForGameplayEvent::CopyPayload(UScriptStruct* Type, void* OutPayload) const
{
	++GPBRecompGESPayloadCalls;
	if (!Frames.Num() || !Type || Frames.Last()->Type != Type) return false;
	Type->CopyScriptStruct(OutPayload, Frames.Last()->Data->GetStructMemory());
	return true;
}

bool UGESAsyncAction_ListenForGameplayEvent::GetIntPayload(int32& OutPayload) const
{
	++GPBRecompGESPayloadCalls;
	const bool bFound = Frames.Num() && !Frames.Last()->Data.IsValid();
	OutPayload = bFound ? Frames.Last()->Integer : 0;
	return bFound;
}

FGameplayTag UGESAsyncAction_ListenForGameplayEvent::GetReceivedTag() const
{
	return Frames.Num() ? Frames.Last()->Tag : FGameplayTag();
}

EGESEventRole UGESAsyncAction_ListenForGameplayEvent::GetReceivedRole() const
{
	return Frames.Num() ? Frames.Last()->Role : EGESEventRole::Local;
}

UObject* UGESAsyncAction_ListenForGameplayEvent::GetSource() const
{
	return Frames.Num() ? Frames.Last()->Source.Get() : nullptr;
}

void UPBRecompGESProbe::PBProbeGESHandler(UObject* ProxyObject)
{
	auto* Proxy = Cast<UGESAsyncAction_ListenForGameplayEvent>(ProxyObject);
	if (!Proxy) return;
	++HandlerCalls;
	LastTagName = Proxy->GetReceivedTag().GetTagName();
	LastProxy = Proxy;
#if WITH_DEV_AUTOMATION_TESTS
	if (OnProbe) OnProbe(Proxy);
#endif
}
