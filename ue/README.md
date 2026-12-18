# UE 4.27 工程源码（commandlet）

这是 `C:\UEProjects\ProjectBoundary` 的源码部分（不含从游戏解出的 `Content/`、`Intermediate/`、`Saved/`、`Binaries/`）。

## 目录

- `ProjectBoundary.uproject`
- `Source/ProjectBoundary/`
  - `PBNewWeaponCommandlet.cpp/.h` —— 新增武器（写 DT/StringTable/ini 相关表）
  - `PBKismetDumpCommandlet.cpp/.h` —— 导出蓝图字节码
  - `PBTypes.h` —— 类型头（`#include "PBGenerated.h"`）
  - `ProjectBoundary.Build.cs`、`ProjectBoundary.cpp/.h`
- `Source/PBDataTable/` —— 数据表模块（自定义 DataTable 行为）
- `Source/*.Target.cs`
- `DefaultEngine.ini` —— 编辑器/cook 所需的关键开关（`cook.AllowCookedDataInEditorBuilds=1` 等）

## 关于 `PBGenerated.h`

`Source/ProjectBoundary/PBGenerated.h`（约 440 KB）**已在仓库里**：它最初由 `tools/gen_ue_types.py`
从 Dumper-7 SDK 自动生成，之后经过 E/F 阶段、深水区与 native 真实化 round10–28 的大量手补（字段/方法/基类修正），
与 `docs/k2/progress.md` 的记录一一对应。

若要从 SDK 重新生成：

1. 用 Dumper-7 从游戏生成 SDK（见 `thirdparty/README.md`）。
2. 改 `tools/gen_ue_types.py` 里的 `SDK` / `OUT` 路径，运行生成 `Source/ProjectBoundary/PBGenerated.h`。
3. 跑 `python ue/apply_pbgenerated_patches.py` 打上 E/F 初期的手修补丁（幂等；见 `PBGENERATED_PATCHES.md`）。
4. 之后各轮的补充（F 阶段 patch 16–46、深水区、native 字段……）**没有全部进补丁脚本**——重生成后需对照
   `docs/k2/progress.md` 各轮手动补回（或直接以仓库这份为准）。

> 注：UE 工程侧 `C:\UEProjects\ProjectBoundary\Source\ProjectBoundary\PBGenerated.h` 与本仓库这份已同步
> （2026-12-18 整理时对齐，并去掉了重复 include）。

## 构建

```powershell
# 需要把本目录放进一个本地短路径工程目录（如 C:\UEProjects\ProjectBoundary）
# 并把解包出的 Content/GameData 相关资源放进去，再：
& "C:\Users\<你>\Epic Games\UE_4.27\Engine\Build\BatchFiles\Build.bat" `
    ProjectBoundaryEditor Win64 Development "C:\UEProjects\ProjectBoundary\ProjectBoundary.uproject" -waitmutex
```

运行时（新增武器）：
```
UE4Editor-Cmd.exe <uproject> -run=PBNewWeapon -stdout -log -unattended -nosplash
```

cook 参考 `docs/side-lines/nova-01/editor-pipeline.md`（注意：cook 前需把 `Content\UI` 挪走）。
