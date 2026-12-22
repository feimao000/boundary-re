# Gameplay Event System（GES）

这是为本仓库调用方编写的本地事件系统，入口是 [PBRecompGES.h](Source/ProjectBoundary/PBRecompGES.h)。
每个 `UWorld` 独立分发；`Local`、`Simulated`、`Server` 是发送者传入的过滤条件，
不代表网络传输、身份校验或权限。此实现不依赖原插件，不保证与其二进制兼容。

## 接入

在游戏线程上创建监听器、绑定回调，再调用 `Activate()`。下例使用仓库自带的测试探针；
实际调用方将 `Probe` 换成自己的对象，回调声明为 `UFUNCTION() void OnEvent(UObject* ProxyObject)`。

```cpp
const FGameplayTag Tag = PBRecompGESTag(TEXT("Event.Character.Killed"));
auto* Listener = UGESAsyncAction_ListenForGameplayEvent::ListenForGameplayEvent(
    World, Tag, false, false, true, nullptr, 0.f, -1, EGESEventMatch::ExactMatch);
if (Listener)
{
    Listener->OnMessageReceived.AddDynamic(Probe, &UPBRecompGESProbe::PBProbeGESHandler);
    Listener->Activate();
    FPBGameplayEventParam_CharacterBeKilled Event{};
    Event.BeKilledCharacter = Character;
    UGESEventManager::BroadcastGameplayEventPayload(World, Tag, EGESEventRole::Server, Event);
    FPBGameplayEventParam_CharacterBeKilled Result{};
    const bool bReceived = Listener->GetPayload(Result);
    Listener->Cancel();
}
```

- 过滤参数依次为 `bLocal, bSimulated, bServer, SourceFilter, TimeoutSeconds, MaxTriggers, Match`。
  `nullptr` 接受任意来源；指定对象则只接受广播时显式传入的同一个 `Source`。
  `IncludeChildren` 接受本标签及其子标签，`ExactMatch` 仅接受本标签。
- 超时从激活时开始，`0` 表示不超时。次数 `-1` 表示不限，正数是投递上限。
  三参数重载接受所有角色、精确匹配，最后一个参数表示是否只触发一次。
  缺少世界、无效标签、全关角色、非法次数或超时均返回空指针。
- 代理激活期间由所属世界持有；监听对象和来源过滤器是弱引用。重复激活或取消没有额外效果。
  取消、到期、耗尽次数或世界退出后不能再激活；控件卸载时应主动取消。
- 广播同步返回投递给多少个代理，并非回调函数数量。先扣次数再执行回调。
  回调中新增的监听从下次广播生效，取消立即生效。嵌套广播结束后恢复外层载荷；
  每个世界最多同时进入 32 层，超限返回 0。
- C++ 可用 `BroadcastGameplayEventPayload` 发送反射结构体，按 `UScriptStruct` 身份读取副本。
  旧接口的类型名字符串不参与判断。外层投递完成后保留最后一条消息，类型不符时读取失败并重置输出。
- 蓝图使用 `Create Gameplay Event Listener` → 绑定 `OnMessageReceived` → `Activate`。
  通过 `Broadcast Gameplay Event` 发送整数；回调将代理转为监听器后读取 `GetIntPayload`、
  `GetReceivedTag`、`GetReceivedRole` 和 `GetSource`。结构体模板接口仅面向 C++。

## 已接入的标签

[模块启动](Source/ProjectBoundary/ProjectBoundary.cpp)注册以下标签，不需要地图提供标签配置：

| 标签 | 本仓库的用途 |
| --- | --- |
| `Event.Character.Killed` | Smoke 用 `Server` 分别发送被击杀结构体和整数。 |
| `Event.Character.Rescued` | Smoke 验证不同的标签不会触发上述监听器。 |
| `Event.Character.KillEnemy` | 本地反馈控件读取 `FPBGameplayEventParam_CharacterKillEnemy.AttackInfo` 并检查已有的发起者信息。 |
| `Event.Character.ArmorDestroy` | 本地反馈控件收到通知后调用已有的护甲反馈处理器，不读取载荷。 |

后两项是本工程的本地接口约定。界面只订阅 `Local`；业务代码仍需在实际事件发生时显式广播。
注册标签不会生成玩法、网络消息或音画资源。

## 迁移与验证

正常拉取分支不需要运行补丁脚本。若另一个工程副本仍保留旧头文件，先同步本分支的源文件，
再对**备份副本**运行 `python ue/apply_pbgenerated_patches.py --ges-only 路径/PBGenerated.h`。
该模式只替换旧空壳并在生成头之前引入 GES；自定义类需手工合并。不要对已经手工修改的头重跑整套历史补丁。

在仓库根目录先运行 Python 回归测试，再按 [README 的构建步骤](README.md#构建)重新构建
`ProjectBoundaryEditor`，沿用其中的 `$UE` 和 `$Project`：

```powershell
python -B -m unittest discover -s ue -p 'test_*.py' -v
& "$UE\Engine\Binaries\Win64\UE4Editor-Cmd.exe" $Project -unattended -nop4 -NullRHI -nosplash -stdout -FullStdOutLogOutput -ExecCmds="Automation RunTests ProjectBoundary.GES" -TestExit="Automation Test Queue Empty"
python ue/run_smoke.py --engine $UE --project $Project --mode world
```

核对自动化日志确实执行了 `Dispatch`、`Lifecycle`、`Reentry` 三项且全部通过。
所有带 `-world` 的 Smoke 模式必须恰好出现一次
`WORLD GES event-chain OK broadcasts=5 deliveries=2 payload-checks=2`，且最终为 `RESULT: 0 fail(s)`。
只有 Python 测试通过，不代表 UHT、UBT、引擎垃圾回收或实际界面已经验证。
