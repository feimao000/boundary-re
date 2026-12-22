# UE 4.27 工程源码（commandlet）

工程入口：[ProjectBoundary.uproject](ProjectBoundary.uproject)。此目录是可维护的源码工程，**不包含游戏地图、资源、编辑器或编译产物**。以下命令在仓库根目录执行，使用 Python 3.12 标准库。

## 更新后如何检查

```powershell
# 仅核对这次检出的工程结构；无需引擎或游戏
python ue/project_check.py --project ue --source-only

# Windows：先核对 UE 4.27.2，再编译 ProjectBoundaryEditor，成功后顺序跑五种模式
python ue/project_check.py --project ue --build --smoke all
```

- 未指定操作时只预检，不启动编辑器。若只要编译，省去 `--smoke all`。构建成功后可用同一安装的 `UE4Editor.exe` 打开上面的工程入口，默认入口为引擎的 Entry 地图，并非游戏关卡。
- 路径优先级：`--project`（目录或 `.uproject` 文件）→ `PB_UE_PROJECT` → 本目录；`--engine` → `UE427_ROOT` → `%ProgramFiles%\Epic Games\UE_4.27`。传入含空格的路径请加引号。引擎根目录是包含 `Engine` 的那一层。
- 使用仓库外的 ProjectBoundary 副本时可加 `--compare-source`：核对仓库 `Source/` 中的 .h/.cpp/.cs 是否在副本中缺失或不同（忽略 CRLF 与 LF 差异）。只读，不同步、不删除本地新增文件。不要把共享的 `PB_UE_PROJECT` 全局指向 PBAssets，建议给各工具传入独立路径。
- 源码预检检查工程描述、两份 Target、两个模块、项目直接引用的同目录 PB 头和生成头的名称与顺序。引擎预检另查 `Build.version` 的 4.27.2、构建脚本、编辑器、Entry 地图和明确启用的必需插件描述文件。它**不代替 UBT、UHT、插件二进制兼容性检查、PIE 或实际关卡验证**。

## 目录

- `ProjectBoundary.uproject`
- `Source/ProjectBoundary/`
  - `PBNewWeaponCommandlet.cpp/.h` —— 新增武器（写 DT/StringTable/ini 相关表）
  - `PBKismetDumpCommandlet.cpp/.h` —— 导出蓝图字节码
  - `PBTypes.h` —— 类型头（`#include "PBGenerated.h"`）
  - `ProjectBoundary.Build.cs`、`ProjectBoundary.cpp/.h`
- `Source/PBDataTable/` —— 数据表模块（自定义 DataTable 行为）
- `Source/*.Target.cs`
- [Config/DefaultEngine.ini](Config/DefaultEngine.ini) 是默认启动配置。根目录的 `DefaultEngine.ini` 是给其他工具读取的独立示例，不会自动合并进当前工程。外部副本保留自己的配置。参见 Epic 的 [UE 4.27 配置层级](https://dev.epicgames.com/documentation/en-us/unreal-engine/configuration-files?application_version=4.27) 和 [插件目录](https://dev.epicgames.com/documentation/en-us/unreal-engine/plugins?application_version=4.27)。

## 关于 `PBGenerated.h`

直接使用入库的 `Source/ProjectBoundary/PBGenerated.h`。它含第 40 轮基类修订等手工改动。早期的生成器和补丁脚本不能完整重放这些改动，**不属于构建步骤**，不要在工作副本上直接覆盖该头文件。历史说明见 [PBGENERATED_PATCHES.md](PBGENERATED_PATCHES.md)。

## 复验 PBRecompSmoke

已经编译过当前源码时，可单独调用 `python ue/run_smoke.py --project ue --mode lp`。可选模式：`default`、`world`、`pcr`、`lp`、`lpconfirm`，或 `all`。后 3 个单项会自动包含 `-world`，`lpconfirm` 还包含 `-lp`。`all` 逐项启动独立进程，即使单项失败也继续，最终任一失败都返回非零。

第 40 轮提交 `82162fe` 引用了当时尚未入库的 `PBRecompGES.h`。没有此头时，世界测试只检查现有三参数接口的空后端行为与调用计数，输出 `mode=boundary-only; SKIP event-chain`。有配套头文件、接口和实现的工作区仍编译完整测试，输出 `mode=event-chain`。两条路径都会将断言失败计入 RESULT。不要创建空头文件来代替缺失的实现。

每次运行都会打印专属报告的路径 `ue/Saved/PBRecompSmoke-<编号>.txt`。脚本只读取这份文件。报告缺失、只含中间结果、指定模式没有执行完或编辑器退出码非零时，脚本都会以非零状态退出。如果测试断言通过但编辑器返回 1，请检查本次 `ue/Saved/Logs/` 中的错误。直接调用命令行工具且不传 `-SmokeRunId` 时，仍写入 `ue/Saved/PBRecompSmoke.txt`。

### 无引擎回归

```powershell
python -B -m unittest discover -s ue -p "test_*.py" -v
python -B -m unittest discover -s tools/assets -p test_setup_pbassets.py -v
python -B -m unittest discover -s tools/levels -p "test_*.py" -v
```

这些测试使用临时目录和模拟进程，不会构建或启动真实的 UE。Windows 启动脚本测试在其他系统上会跳过。

运行时（新增武器）：
```
%UE427_ROOT%\Engine\Binaries\Win64\UE4Editor-Cmd.exe ue\ProjectBoundary.uproject -run=PBNewWeapon -stdout -log -unattended -nosplash
```

cook 参考 `docs/side-lines/nova-01/editor-pipeline.md`（注意：cook 前需把 `Content\UI` 挪走）。
