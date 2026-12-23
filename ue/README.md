# UE 4.27 工程源码（commandlet）

这就是 UE 4.27 工程目录 `ue/`（`ProjectBoundary.uproject` + `Source/` + `DefaultEngine.ini`；不含从游戏解出的 `Content/`、`Intermediate/`、`Saved/`、`Binaries/`）。

## 目录

- `ProjectBoundary.uproject`
- `Source/ProjectBoundary/`
  - [GES 事件系统](GES.md) —— 监听和广播接口、界面事件约定、旧头文件迁移与验证
  - `PBNewWeaponCommandlet.cpp/.h` —— 新增武器（写 DT/StringTable/ini 相关表）
  - `PBKismetDumpCommandlet.cpp/.h` —— 导出蓝图字节码
  - `PBTypes.h` —— 类型头（`#include "PBGenerated.h"`）
  - `ProjectBoundary.Build.cs`、`ProjectBoundary.cpp/.h`
- `Source/PBDataTable/` —— 数据表模块（自定义 DataTable 行为）
- `Source/*.Target.cs`
- `DefaultEngine.ini` 是放在工程根目录的示例。UE 项目通常从 `Config/DefaultEngine.ini` 读取配置，仓库未附带该路径下的文件。复验时需单独核对编辑器实际加载的配置。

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

> 注：2026-12-18 整理时已把本仓库这份与当时 UE 工程侧副本对齐（并去掉了重复 include）；此后仓库 `ue/` 即源。

## 构建

```powershell
# 在仓库根执行；本目录就是 UE 工程（若路径过长/含中文，可把 ue\ 拷到短路径再建）
# 先把解包出的 Content/GameData 相关资源放进 ue\Content\...
$UE = $env:UE427_ROOT
if (-not $UE) { $UE = Join-Path $env:ProgramFiles 'Epic Games\UE_4.27' }
$Project = (Resolve-Path -LiteralPath 'ue\ProjectBoundary.uproject' -ErrorAction Stop).Path
& "$UE\Engine\Build\BatchFiles\Build.bat" `
    ProjectBoundaryEditor Win64 Development "-Project=$Project" -WaitMutex
if ($LASTEXITCODE -ne 0) { throw "ProjectBoundaryEditor 构建失败，退出码 $LASTEXITCODE" }
```

## 复验 PBRecompSmoke

更新代码后先重新构建编辑器目标。使用 Python 3.12 在仓库根目录执行下面的命令，复验第 35 轮记录的 `-world -lp` 模式。

```powershell
python ue/run_smoke.py --mode lp
```

脚本从 `UE427_ROOT` 或上面的默认安装目录查找编辑器，也可用 `--engine` 指定引擎根目录。可选模式有 `default`、`world`、`pcr`、`lp`、`lpconfirm`。后三种模式自动带上 `-world`，`lpconfirm` 还会启用 `-lp`。这些测试在命令行中运行，PIE 和实际对局需要另行验证。

每次运行都会打印专属报告的路径 `ue/Saved/PBRecompSmoke-<编号>.txt`。脚本只读取这份文件。报告缺失、只含中间结果、指定模式没有执行完或编辑器退出码非零时，脚本都会以非零状态退出。如果测试断言通过但编辑器返回 1，请检查本次 `ue/Saved/Logs/` 中的错误。直接调用命令行工具且不传 `-SmokeRunId` 时，仍写入 `ue/Saved/PBRecompSmoke.txt`。

没有 UE 时可用 `python -B -m unittest discover -s ue -p test_run_smoke.py -v` 检查脚本如何处理报告和退出码。测试使用临时 Python 子进程模拟编辑器，仅验证脚本行为。

运行时（新增武器）：
```
%UE427_ROOT%\Engine\Binaries\Win64\UE4Editor-Cmd.exe ue\ProjectBoundary.uproject -run=PBNewWeapon -stdout -log -unattended -nosplash
```

cook 参考 `docs/side-lines/nova-01/editor-pipeline.md`（注意：cook 前需把 `Content\UI` 挪走）。
