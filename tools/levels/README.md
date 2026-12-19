# tools/levels — 《边境》关卡（.umap）导出 → UE4.27 编辑器重建

把 `RE/work/game/.../Content/Maps` 下全部 92 张 cooked `.umap`（+.uexp）解析成实体 JSON，再在 UE4.27 编辑器里
用 Python 重建 `.umap`（StaticMeshActor / 原始灯光 / PlayerStart / NavMeshBoundsVolume）。

大产物（导出 JSON、覆盖表、重建日志、结果）在 `<RE_ROOT>/out/levels_work/`（不进仓库）；重建出的地图在
`<PB_UE_PROJECT>/Content/Maps/LevelsRebuilt/`（不进仓库）。

## 文件

| 文件 | 作用 |
|---|---|
| `umap.py` | UE4.27 包解析器：summary / names / imports / exports / FPropertyTag 遍历 / 常见 struct+array 解码 / ISM PerInstanceSMData / 矩阵→TRS / `extract_level()` |
| `export_levels.py` | 批量导出 92 张图 → `export/<map>.json` + `export_index.tsv` + `meshes_referenced.tsv` + `export_summary.json` |
| `make_rebuild_config.py` | 生成 `rebuild_config*.json`（jobs、asset 路径、remap、max_items、nav 等） |
| `rebuild_in_ue.py` | **在 UE4.27 编辑器进程里运行**的 Python：按 JSON 重建地图并保存 |
| `run_ue_python.ps1` | 启动完整编辑器 `UE4Editor.exe -EnablePlugins=EditorScriptingUtilities -ExecCmds="py <script>"`、带超时/日志 |
| `make_coverage.py` | 合并 `export_index.tsv` + `rebuild/*.json` → `coverage.tsv`（每图状态/还原程度/缺口） |

## 复现（从零）

```powershell
# 路径约定（均在 REPRODUCE.md §0 口径内；外置路径走环境变量）:
#   RE_ROOT       工作区根（默认 = 仓库根）:  out/ work/ 在这里
#   UE427_ROOT    UE 4.27 安装目录（默认 %ProgramFiles%\Epic Games\UE_4.27）
#   PB_UE_PROJECT UE 工程目录（默认 <仓库>/../UEProjects/ProjectBoundary；本机实际是 C:\UEProjects\ProjectBoundary，可设此变量）
#   BOUNDARY_GAME_DIR 游戏根（默认 <仓库>/../boundary-game）
$repo = (Get-Location).Path
$re   = if ($env:RE_ROOT) { $env:RE_ROOT } else { $repo }
$wd   = Join-Path $re "out\levels_work"
$maps = Join-Path $re "work\game\ProjectBoundary\Content\Paks\pakchunk1-WindowsClient\ProjectBoundary\Content\Maps"
# 若 UE 工程不在默认 <仓库>/../UEProjects/ProjectBoundary，自行设置（本机实测工程在 C:\UEProjects\ProjectBoundary）：
#   $env:PB_UE_PROJECT = "<你的 UE 工程目录>"

# 1) 全量导出（~14 s，92 图）
python tools\levels\export_levels.py --maps-root $maps --out-dir $wd

# 2) 生成重建配置（默认全部 92 图；--only Warehouse 可只做一张；--remap 见下）
python tools\levels\make_rebuild_config.py --work-dir $wd --out $wd\rebuild_config_all.json

# 3) 在完整 UE4.27 编辑器里重建（约 15–30 分钟；脚本结束会 quit_editor）
powershell -NoProfile -ExecutionPolicy Bypass -File tools\levels\run_ue_python.ps1 `
  -Script tools\levels\rebuild_in_ue.py -Log $wd\ue_rebuild_all.log -Config $wd\rebuild_config_all.json -TimeoutSec 3600

# 4) 覆盖表（--ue-project 或 $PB_UE_PROJECT 指向 UE 工程；--rebuilt-dir 可覆盖 LevelsRebuilt 目录）
python tools\levels\make_coverage.py --work-dir $wd
```

注意：
- 必须用**完整编辑器**（`$UE427_ROOT/Engine/Binaries/Win64/UE4Editor.exe`），不是 `UE4Editor-Cmd.exe`；后者没有 `EditorLevelLibrary`（EditorScriptingUtilities 的 Python 绑定只在完整编辑器 tick 后注册）。
- `EditorLevelLibrary` / `EditorAssetLibrary` 来自 `EditorScriptingUtilities` 插件（项目未启用），所以用 `-EnablePlugins=EditorScriptingUtilities` 命令行启用，不改 uproject。
- 并发：若别的 agent 正在 UBT 构建、替换 `UE4Editor-ProjectBoundary.dll`，编辑器启动会报 `Unable to load module ... couldn't be loaded by the OS` 并退出；等构建结束重跑即可（本轮遇到一次）。长时间编辑器自动化建议用**独立工程副本**（`$PB_UE_PROJECT` 指向副本，如 `C:\UEProjects\PBLevels`），别占共享工程的 DLL。
- 重跑时 `skip_existing=true` 会跳过已有 `ok=true` 的 `rebuild/<map>.json`；强制重来给 `make_rebuild_config.py` 加 `--no-skip-existing`（必要时先删 `rebuild/` 下对应结果）。

## 重建策略（当前 = 占位几何 + 原始灯光）

- **StaticMeshActor**：每个 StaticMeshComponent 一个 actor（世界变换 = 组件 AttachParent 链组合）；每个 ISM 实例展开成一个
  actor（世界矩阵 = 实例 FMatrix × 组件世界矩阵，分解为 loc/rot/scale）。
  - `/Engine/BasicShapes/*`（Cube/Sphere/Cylinder/Plane/Cone，`None.Cube`/`Cube1` 归一化）→ 直接用引擎自带网格，**尺寸为原尺寸**。
  - `/Game/...` 的 mesh → 目前用 `/Engine/BasicShapes/Cube` **占位**（保留原 loc/rot/scale）。
  - 回读证据：每图结果 `rebuild/<map>.json` 里 `sm_engine` / `sm_placeholder` / `sm_remap` 计数。
- **灯光**：RectLight / PointLight / SpotLight / DirectionalLight / SkyLight / ExponentialHeightFog 按原 actor 重建，
  逐属性写回（Intensity、LightColor、AttenuationRadius、SourceWidth/Height、Inner/OuterConeAngle、BarnDoor*、Temperature、
  Mobility、CastShadows、IndirectLightingIntensity 等；snake_case 映射 + 类型转换；失败计数 `prop_fail`）。
- **PlayerStart**：`other` 中 cls=PlayerStart 的 actor 用 `unreal.PlayerStart` 重建。
- **导航**：每张有几何的图放一个 `NavMeshBoundsVolume` 覆盖可建 mesh 的 bbox（±1200，中心对齐），并执行
  `RebuildNavigation` 控制台命令（仅记录 `nav_rebuild_cmd=1`，**未验证 navmesh 真的生成**）。
- **未重建**：BlockingVolume / NavMeshBoundsVolume（原图）/ PostProcessVolume / ReflectionCapture / Decal / SkeletalMeshActor /
  BP actor（玩法逻辑、蓝图组件）/ SkeletalMesh / 粒子 / 流送子关卡合并 / 材质贴图重连。详见 `coverage.tsv` 的 gaps。

## 真网格 remap（等 assets 的 glTF/UE 导入结果）

`make_rebuild_config.py --remap <mesh_remap.tsv>`：TSV 两列 `原 /Game/...Mesh.Mesh<TAB>UE资产对象路径（如 /Game/Maps/LevelsRebuilt/Meshes/SM_X）`。
`rebuild_in_ue.py` 的 `resolve_mesh()` 先查 remap → `unreal.load_asset()` 成功就用真网格（计入 `sm_remap`），否则回退 `/Engine/BasicShapes/Cube`。
原 mesh 路径保持 `/Game/...` 形式（与 assets manifest 的 `game_path` 对应）作为 key 最稳。

## 解析格式要点（实测 UE4.27.2，供接手）

- cooked `umap` + `uexp` 分离：`umap` = 头/名字/导入/导出表，`uexp` = 导出数据；`SerialOffset` 是 `[umap][uexp]` 拼接后的绝对偏移（`rel = off - len(umap)`）。
- summary：`LegacyFileVersion=-7`，`LegacyUE3Version`，`FileVersionUE4/LicenseeUE4`；`PKG_FilterEditorOnly(0x80000000)` 时**没有** LocalizationId，导入表 28B/条（否则 36B，尾部多一个 FName PackageName）。导出表 104B/条。
- `FPropertyTag`：Name FName；None（名字解析为 "None"，本包 index 不一定是 0）终止；Type FName；Size i32；ArrayIndex i32；
  按类型附加（StructProperty→StructName+Guid16；BoolProperty→1B BoolVal；Byte/EnumProperty→EnumName FName；ArrayProperty→InnerType FName；Set/Map 类似）；
  HasPropertyGuid u8（+16B）；随后 Size 字节值。
- 枚举 `ByteProperty/EnumProperty` 在 cooked 里是 **FName**（如 `EComponentMobility::Static`、`ELightUnits::Candelas`）。
- `FColor` 内存序是 **B,G,R,A**（`Math/Color.h`）→ 解码后转回 RGBA。
- 结构体值：引擎原生结构（Vector/Rotator/LinearColor/Color/Guid/Quat/Box/BoxSphereBounds…）是裸内存布局；未知结构体保留 raw hex。
  数组：count i32；ObjectProperty→index 数组；StructProperty→先内嵌一个 FPropertyTag 再裸元素（本工具按已知 struct 尺寸解）；未知存 raw。
- actor 导出在属性表之后有 4 字节（UObject guid 块：`i32 0, i32 N, N×(01 01+Guid16)`；灯光/actor N=0 即 4B，StaticMeshComponent N=1 即 26B，ISM N=1..4）。
- **ISM**：`UInstancedStaticMeshComponent::Serialize` 在 UObject 尾部后追加：`bCooked(4)=1`、`BulkSerialize PerInstanceSMData [i32 64, i32 count, count×FMatrix(64B)]`、
  `BulkSerialize PerInstanceSMCustomData [i32 4, i32 count, float×count]`、`u64 renderDataSize + data`。FMatrix 行= X/Y/Z 轴+平移（第 4 行），解出 loc/rot/scale（含负 scale / 行列式符号处理）。
- 组件树：`Actor.RootComponent` → `RootComponent` 路径；子组件 `AttachParent`；世界变换 = 沿链 `local × parent`（行向量约定）。actor 的 outer = Level export。
- 地图导出：actor exports 的 outer == Level export；Level 导出（`PersistentLevel`）自身的 `Actors` 序列化在属性之后（未解，靠 outer 关系取 actor 列表即可，实测 907/907 匹配）。
- 编辑器保存的 `.umap`（非 cooked，无 `.uexp`）：无 `FilterEditorOnly`，import 36B；导出数据在文件内绝对偏移；`data()` 已适配（`verify_rebuilt.py` 独立回读用）。
