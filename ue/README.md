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

## 注意：`PBGenerated.h` 不在仓库里

它是 `tools/gen_ue_types.py` 从游戏反射（Dumper-7 SDK）自动生成的类型定义，属于衍生数据。
复现时：

1. 用 Dumper-7 从游戏生成 SDK（见 `thirdparty/README.md`）。
2. 改 `tools/gen_ue_types.py` 里的 `SDK` / `OUT` 路径。
3. 运行它生成 `Source/ProjectBoundary/PBGenerated.h`。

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

cook 参考 `docs/docs_EDITOR_PIPELINE.md`（注意：cook 前需把 `Content\UI` 挪走）。
