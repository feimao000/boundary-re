#include "CoreMinimal.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "PBRecompGES.h"
#include "Engine/World.h"
#include "Misc/AutomationTest.h"

namespace PBRecompGESTests
{
	using FTestGESListener = UGESAsyncAction_ListenForGameplayEvent;

	// 不借用编辑器当前地图。出现提前返回时也销毁测试世界及其子系统。
	struct FScopedGESTestWorld
	{
		UWorld* const World = UWorld::CreateWorld(EWorldType::Game, false);
		~FScopedGESTestWorld()
		{
			if (World) World->DestroyWorld(false);
		}
	};

	static UPBRecompGESProbe* BindProbe(FTestGESListener* Listener)
	{
		UPBRecompGESProbe* Probe = NewObject<UPBRecompGESProbe>(GetTransientPackage());
		Listener->OnMessageReceived.AddDynamic(Probe, &UPBRecompGESProbe::PBProbeGESHandler);
		return Probe;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPBRecompGESDispatchTest, "ProjectBoundary.GES.Dispatch",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::CommandletContext | EAutomationTestFlags::EngineFilter)

bool FPBRecompGESDispatchTest::RunTest(const FString& Parameters)
{
	using namespace PBRecompGESTests;
	FScopedGESTestWorld First, Other;
	const FGameplayTag Parent = PBRecompGESTag(TEXT("Event.Character"));
	const FGameplayTag Child = PBRecompGESTag(TEXT("Event.Character.Killed"));
	const FGameplayTag Sibling = PBRecompGESTag(TEXT("Event.Character.Rescued"));
	if (!First.World || !Other.World || !Parent.IsValid() || !Child.IsValid() || !Sibling.IsValid())
	{
		AddError(TEXT("Missing test world or registered gameplay tag"));
		return false;
	}

	auto* Source = NewObject<UPBRecompGESProbe>(GetTransientPackage());
	auto* Exact = FTestGESListener::ListenForGameplayEvent(First.World, Child, false, false, true,
		Source, 0.f, -1, EGESEventMatch::ExactMatch);
	auto* Tree = FTestGESListener::ListenForGameplayEvent(First.World, Parent, true, true, false,
		nullptr, 0.f, -1, EGESEventMatch::IncludeChildren);
	if (!Exact || !Tree)
	{
		AddError(TEXT("Failed to create listeners"));
		return false;
	}
	auto* ExactProbe = BindProbe(Exact);
	auto* TreeProbe = BindProbe(Tree);
	UGESEventManager::K2_BroadcastEvent(First.World, Child, EGESEventRole::Server, 1, Source);
	TestEqual(TEXT("No delivery before activation"), ExactProbe->HandlerCalls, 0);
	Exact->Activate();
	Exact->Activate();
	Tree->Activate();

	UGESEventManager::K2_BroadcastEvent(Other.World, Child, EGESEventRole::Server, 2, Source);
	UGESEventManager::K2_BroadcastEvent(First.World, Child, EGESEventRole::Server, 3, TreeProbe);
	UGESEventManager::K2_BroadcastEvent(First.World, Sibling, EGESEventRole::Server, 4, Source);
	TestEqual(TEXT("Wrong world, source or tag rejected"), ExactProbe->HandlerCalls, 0);
	UGESEventManager::K2_BroadcastEvent(First.World, Child, EGESEventRole::Server, 5, Source);
	TestEqual(TEXT("Activate is idempotent"), ExactProbe->HandlerCalls, 1);
	TestTrue(TEXT("Delegate receives the exact proxy"), ExactProbe->LastProxy.Get() == Exact);
	TestEqual(TEXT("Server excluded by second listener"), TreeProbe->HandlerCalls, 0);
	UGESEventManager::K2_BroadcastEvent(First.World, Child, EGESEventRole::Local, 6, Source);
	UGESEventManager::K2_BroadcastEvent(First.World, Sibling, EGESEventRole::Simulated, 7);
	TestEqual(TEXT("Both matching children delivered"), TreeProbe->HandlerCalls, 2);
	TestTrue(TEXT("Callback sees the actual child tag"), TreeProbe->LastTagName == Sibling.GetTagName());
	TestEqual(TEXT("Local excluded by server-only listener"), ExactProbe->HandlerCalls, 1);
	int32 Payload = 0;
	TestTrue(TEXT("Filtered broadcasts preserve the previous payload"), Exact->GetPayload(Payload) && Payload == 5);
	Exact->Cancel();
	Exact->Cancel();
	UGESEventManager::K2_BroadcastEvent(First.World, Child, EGESEventRole::Server, 8, Source);
	TestEqual(TEXT("No delivery after cancellation"), ExactProbe->HandlerCalls, 1);
	TestTrue(TEXT("Cancellation preserves last payload"), Exact->GetPayload(Payload) && Payload == 5);
	Tree->Cancel();
	return !HasAnyErrors();
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPBRecompGESLifecycleTest, "ProjectBoundary.GES.Lifecycle",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::CommandletContext | EAutomationTestFlags::EngineFilter)

bool FPBRecompGESLifecycleTest::RunTest(const FString& Parameters)
{
	using namespace PBRecompGESTests;
	FScopedGESTestWorld TestWorld;
	UWorld* World = TestWorld.World;
	const FGameplayTag Tag = PBRecompGESTag(TEXT("Event.Character.Killed"));
	if (!World || !Tag.IsValid())
	{
		AddError(TEXT("Missing test world or registered gameplay tag"));
		return false;
	}
	TestTrue(TEXT("Missing context rejected"), !FTestGESListener::ListenForGameplayEvent(nullptr, Tag, false));
	TestTrue(TEXT("Invalid tag rejected"), !FTestGESListener::ListenForGameplayEvent(World, FGameplayTag(), false));
	TestTrue(TEXT("Empty role mask rejected"), !FTestGESListener::ListenForGameplayEvent(World, Tag,
		false, false, false, nullptr, 0.f, -1, EGESEventMatch::ExactMatch));
	TestTrue(TEXT("Zero trigger budget rejected"), !FTestGESListener::ListenForGameplayEvent(World, Tag,
		true, false, false, nullptr, 0.f, 0, EGESEventMatch::ExactMatch));
	TestTrue(TEXT("Negative timeout rejected"), !FTestGESListener::ListenForGameplayEvent(World, Tag,
		true, false, false, nullptr, -1.f, 1, EGESEventMatch::ExactMatch));

	auto* Once = FTestGESListener::ListenForGameplayEvent(World, Tag, true);
	auto* Twice = FTestGESListener::ListenForGameplayEvent(World, Tag, true, false, false,
		nullptr, 0.f, 2, EGESEventMatch::ExactMatch);
	if (!Once || !Twice)
	{
		AddError(TEXT("Failed to create finite listeners"));
		return false;
	}
	auto* OnceProbe = BindProbe(Once);
	auto* TwiceProbe = BindProbe(Twice);
	Once->Activate();
	Twice->Activate();
	UGESEventManager::K2_BroadcastEvent(World, Tag, EGESEventRole::Local, 11);
	TestFalse(TEXT("One-shot listener automatically cancelled"), Once->IsActive());
	TestTrue(TEXT("Removing a sibling does not skip the next listener"),
		Twice->IsActive() && TwiceProbe->HandlerCalls == 1);
	UGESEventManager::K2_BroadcastEvent(World, Tag, EGESEventRole::Local, 12);
	UGESEventManager::K2_BroadcastEvent(World, Tag, EGESEventRole::Local, 13);
	TestEqual(TEXT("One-shot callback count"), OnceProbe->HandlerCalls, 1);
	TestEqual(TEXT("Two-shot callback count"), TwiceProbe->HandlerCalls, 2);
	TestFalse(TEXT("Trigger budget exhausted"), Twice->IsActive());
	int32 Payload = 0;
	TestTrue(TEXT("One-shot payload retained"), Once->GetPayload(Payload) && Payload == 11);
	TestTrue(TEXT("Two-shot payload retained"), Twice->GetPayload(Payload) && Payload == 12);

	// 定时器属于临时世界；不手工推进同一引擎帧，也不修改全局帧号。
	TWeakObjectPtr<FTestGESListener> Timed;
	{
		FScopedGESTestWorld Temporary;
		if (!Temporary.World)
		{
			AddError(TEXT("Failed to create temporary test world"));
			return false;
		}
		Timed = FTestGESListener::ListenForGameplayEvent(Temporary.World, Tag, true, false, false,
			nullptr, 5.f, -1, EGESEventMatch::ExactMatch);
		if (!Timed.IsValid())
		{
			AddError(TEXT("Failed to create timed listener"));
			return false;
		}
		Timed->Activate();
		TestTrue(TEXT("Timed listener activated"), Timed->IsActive());
	}
	TestTrue(TEXT("Destroying the world releases its active listener"), !Timed.IsValid() || !Timed->IsActive());
	return !HasAnyErrors();
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPBRecompGESReentryTest, "ProjectBoundary.GES.Reentry",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::CommandletContext | EAutomationTestFlags::EngineFilter)

bool FPBRecompGESReentryTest::RunTest(const FString& Parameters)
{
	using namespace PBRecompGESTests;
	FScopedGESTestWorld TestWorld;
	UWorld* World = TestWorld.World;
	const FGameplayTag Tag = PBRecompGESTag(TEXT("Event.Character.Killed"));
	auto* First = FTestGESListener::ListenForGameplayEvent(World, Tag, false);
	auto* Removed = FTestGESListener::ListenForGameplayEvent(World, Tag, false);
	auto* Late = FTestGESListener::ListenForGameplayEvent(World, Tag, true);
	if (!First || !Removed || !Late)
	{
		AddError(TEXT("Failed to create reentry listeners"));
		return false;
	}
	auto* FirstProbe = BindProbe(First);
	auto* RemovedProbe = BindProbe(Removed);
	auto* LateProbe = BindProbe(Late);
	First->Activate();
	Removed->Activate();
	FirstProbe->OnProbe = [this, World, Tag, Removed, Late](FTestGESListener* Proxy)
	{
		int32 Value = 0;
		TestTrue(TEXT("Payload available during dispatch"), Proxy->GetPayload(Value));
		if (Value != 11) return;
		Removed->Cancel();
		Late->Activate();
		const int32 Count = UGESEventManager::K2_BroadcastEvent(World, Tag, EGESEventRole::Server, 22);
		TestEqual(TEXT("Nested call sees the new listener"), Count, 2);
		TestTrue(TEXT("Outer frame restored"), Proxy->GetPayload(Value) && Value == 11
			&& Proxy->GetReceivedRole() == EGESEventRole::Local);
	};
	const int32 Count = UGESEventManager::K2_BroadcastEvent(World, Tag, EGESEventRole::Local, 11);
	TestEqual(TEXT("Outer snapshot skips cancelled listener"), Count, 1);
	TestEqual(TEXT("Two frames on first listener"), FirstProbe->HandlerCalls, 2);
	TestEqual(TEXT("Cancelled before its turn"), RemovedProbe->HandlerCalls, 0);
	int32 Payload = 0;
	TestTrue(TEXT("Late listener got only the inner event"), LateProbe->HandlerCalls == 1
		&& Late->GetPayload(Payload) && Payload == 22);

	// 即使转发形成环，也应在达到上限时停止，且退出后仍可正常发送。
	FirstProbe->OnProbe = [World, Tag](FTestGESListener* Proxy)
	{
		int32 Value = 0;
		if (Proxy->GetPayload(Value) && Value < 40)
			UGESEventManager::K2_BroadcastEvent(World, Tag, EGESEventRole::Local, Value + 1);
	};
	UGESEventManager::K2_BroadcastEvent(World, Tag, EGESEventRole::Local, 1);
	FirstProbe->OnProbe = nullptr;
	TestEqual(TEXT("Cyclic forwarding bounded at 32 frames"), FirstProbe->HandlerCalls, 34);
	TestEqual(TEXT("Subsequent event still delivered"),
		UGESEventManager::K2_BroadcastEvent(World, Tag, EGESEventRole::Local, 99), 1);
	First->Cancel();
	return !HasAnyErrors();
}

#endif // WITH_DEV_AUTOMATION_TESTS
