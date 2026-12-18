# PBGenerated.h 的 E 阶段手修补丁（历史记录）

> ⚠ **本文是 E 阶段初期的 8 处手修记录（历史快照）**。`ue/Source/ProjectBoundary/PBGenerated.h`
> **现在已在仓库里**（含之后 F 阶段 / 深水区 / native round10–28 的全部补充；见 `docs/k2/progress.md`）。
> 下面只列了最早那 8 处；之后的补丁（16–46 等）与字段补充没写进本文件，重新生成 PBGenerated 后需对照 progress 手动补回。

`ue/Source/ProjectBoundary/PBGenerated.h` 由 `tools/gen_ue_types.py` 从 Dumper-7 SDK 自动生成，
之后手修（见 `ue/README.md`）。

E 阶段把 8 个 BP 类移植进 UE4.27 工程时，发现生成头有缺口（字段/方法缺失、基类被简化），
我们直接手改过它。**重新生成 PBGenerated.h 之后要跑一遍**：

```
python ue/apply_pbgenerated_patches.py            # 默认 ./Source/ProjectBoundary/PBGenerated.h
python ue/apply_pbgenerated_patches.py <path>     # 或指定路径
```

脚本幂等（已打过就不动）。共 8 处修改：

1. **所有 class 的 `GENERATED_BODY()` 之后补 `public:`**（1263 处）——
   生成器把 UPROPERTY 字段写在 class 默认的 private 区，外部访问报 C2248。
2. **APBPlayerState 基类** `AActor` → `APlayerState`（SDK 里是 APlayerState；否则 `GetPlayerName()` 不存在）；
   并补 `UPROPERTY FName PossessedCharacterId;`（SDK 有、生成器漏了）。
3. **APBPlayerController 基类** `AActor` → `APlayerController`（SDK 原样；
   否则 `SetInputMode_GameOnly(this)` / `GetLocalPlayerSubsystem(this,…)`（要 UObject*/APlayerController*）编不过、bShowMouseCursor 不存在）。
4. **UPBUserWidget** 补 `void PBAddWidgetToViewport(EWidgetContainerType ContainerType, int32 ZOrder);` 声明
   （实现占位在 `PBRecompUserWidgetExt.cpp`，近似 AddToViewport）。
5. **UPBLocalPlayer** 补 `UPROPERTY FConfirmInfo CurrentConfirmInfo;`、
   `void OnlyCloseConfirmPage();`、`void ClickButton(bool bClickConfirm);`
   （声明加在生成类里；实现占位 `PBRecompLocalPlayerExt.cpp`）。
   注：SDK 里 UPBLocalPlayer 基类是 ULocalPlayer，生成头是 UObject —— 这一条**没改**（见下）。
6. **UPBGameplayEventManager** 补 `TArray<FScriptDelegate> StateHasChangedEvent;`
   （SDK 是 multicast delegate；Tutorials 的 ubergraph 用 Add/Remove → TArray 的方法）。
7. **UPBWidget** 补 `void UpdateMemberIcons();` 声明（实现占位 `PBRecompNativeExt2.cpp`）。
8. **APBGameMode** 补 `void UpdateGameServerJoinability(bool bJoinable);` 声明（同上）。

已知未修：
- UPBLocalPlayer 基类仍是 `UObject`（SDK 是 `ULocalPlayer`）→ 运行时 GetWorld 相关可能不对。
- 所有补出来的方法都是**空实现占位**（真正 native 行为未重建）。
- PBGenerated.h 里还有生成器留的 “property is not initialized properly” 一类 UE 日志（运行 UE4Editor-Cmd 时可见），是生成质量的欠账。

参考：`docs/k2/progress.md`（E 阶段全程记录）、`docs/k2/sdkcompile-summary.md`。
