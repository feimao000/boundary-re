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
| `make_import_config.py` | 按 assets manifest（glTF）生成 `import_config*.json` + 初始 `mesh_remap*.tsv`（只取地图真正引用的 mesh） |
| `import_meshes_in_ue.py` | **编辑器内** `AssetImportTask` 批量导入 glTF → `/Game/Maps/LevelsRebuilt/Meshes/...`（需 `GLTFImporter` 插件） |
| `make_remap_from_import.py` | 从导入结果生成 `mesh_remap.tsv`（orig ref/base → 导入的 StaticMesh 资产路径） |
| `make_coverage.py` | 合并 `export_index.tsv` + `rebuild_real/*.json`（没有则 `rebuild/*.json`）→ `coverage.tsv`（每图状态/还原程度/缺口） |
| `make_report_appendix.py` | 用 `coverage.tsv` 重新生成 `RE/out/team/levels.md` 的 §6 汇总 + 附录 A 逐图清单 |

## 复现（从零）

```powershell
# 路径约定（均在 REPRODUCE.md §0 口径内；外置路径走环境变量）:
#   RE_ROOT       工作区根（默认 = 仓库根）:  out/ work/ 在这里
#   UE427_ROOT    UE 4.27 安装目录（默认 %ProgramFiles%\Epic Games\UE_4.27）
#   PB_UE_PROJECT UE 工程目录（默认 <仓库>/../UEProjects/ProjectBoundary；工程在别处就设此变量）
#   BOUNDARY_GAME_DIR 游戏根（默认 <仓库>/../boundary-game）
$repo = (Get-Location).Path
$re   = if ($env:RE_ROOT) { $env:RE_ROOT } else { $repo }
$wd   = Join-Path $re "out\levels_work"
$maps = Join-Path $re "work\game\ProjectBoundary\Content\Paks\pakchunk1-WindowsClient\ProjectBoundary\Content\Maps"
# 若 UE 工程不在默认 <仓库>/../UEProjects/ProjectBoundary，自行设置：
#   $env:PB_UE_PROJECT = "<你的 UE 工程目录>"

# 1) 全量导出（~14 s，92 图）
python tools\levels\export_levels.py --maps-root $maps --out-dir $wd

# 2) 生成重建配置（默认全部 92 图；--only Warehouse 可只做一张；--remap 见下）
python tools\levels\make_rebuild_config.py --work-dir $wd --out $wd\rebuild_config_all.json

# 3) 在完整 UE4.27 编辑器里重建（单进程连续建 50+ 张会 OOM；建议 --range 分批，见下）
powershell -NoProfile -ExecutionPolicy Bypass -File tools\levels\run_ue_python.ps1 `
  -Script tools\levels\rebuild_in_ue.py -Log $wd\ue_rebuild_all.log -Config $wd\rebuild_config_all.json -TimeoutSec 3600

# 4) 覆盖表（--ue-project 或 $PB_UE_PROJECT 指向 UE 工程；--rebuilt-dir 可覆盖 LevelsRebuilt 目录）
python tools\levels\make_coverage.py --work-dir $wd
```

注意：
- 必须用**完整编辑器**（`$UE427_ROOT/Engine/Binaries/Win64/UE4Editor.exe`），不是 `UE4Editor-Cmd.exe`；后者没有 `EditorLevelLibrary`（EditorScriptingUtilities 的 Python 绑定只在完整编辑器 tick 后注册）。
- `EditorLevelLibrary` / `EditorAssetLibrary` 来自 `EditorScriptingUtilities` 插件（项目未启用），所以用 `-EnablePlugins=EditorScriptingUtilities` 命令行启用，不改 uproject。
- 并发：若别的 agent 正在 UBT 构建、替换 `UE4Editor-ProjectBoundary.dll`，编辑器启动会报 `Unable to load module ... couldn't be loaded by the OS` 并退出；等构建结束重跑即可（本轮遇到一次）。长时间编辑器自动化建议用**独立工程副本**（把工程拷到短路径副本，`$PB_UE_PROJECT` 指向它），别占共享工程的 DLL。
- 重跑时 `skip_existing=true` 会跳过已有 `ok=true` 的 `rebuild/<map>.json`；强制重来给 `make_rebuild_config.py` 加 `--no-skip-existing`（必要时先删 `rebuild/` 下对应结果）。
- **OOM**：单进程 `new_level`+spawn 连续 51 张图后编辑器在 SpawnActor 时 `Ran out of memory ...`（Peak UsedVirtual 89GB）。用 `make_rebuild_config.py --range 1:30` 等把 jobs 切片，**每批一个新编辑器进程**（本轮 5 批：1:30 / 31:40 / 41:47 / 48:78 / 79:92）。
- **退出挂起**：脚本 `quit_editor()` 后进程可能停在 shutdown（日志停在 Audio shutdown、CPU 仍走）；runner 的 `HasExited` 会一直等到 `TimeoutSec`。做法：盯 `rebuild*_run.log` 出现 `=== rebuild done ===` 后就 `taskkill` 对应的 PBLevels `UE4Editor`（结果已写盘）；下一轮可直接改 runner。
- UE 若不在默认 `%ProgramFiles%\Epic Games\UE_4.27`（例如装在用户目录），设 `$env:UE427_ROOT` 指向 UE 4.27 安装目录。

## 重建策略（两轮：占位几何 → 真网格 remap）

- **StaticMeshActor**：每个 StaticMeshComponent 一个 actor（世界变换 = 组件 AttachParent 链组合）；每个 ISM 实例展开成一个
  actor（世界矩阵 = 实例 FMatrix × 组件世界矩阵，分解为 loc/rot/scale）。
  - `/Engine/BasicShapes/*`（Cube/Sphere/Cylinder/Plane/Cone，`None.Cube`/`Cube1` 归一化）→ 直接用引擎自带网格，**尺寸为原尺寸**。
  - `/Game/...` 的 mesh → Pass 1 用 `/Engine/BasicShapes/Cube` **占位**；Pass 2 按 `mesh_remap.tsv` 用导入的真网格（`resolve_mesh()` 查 remap → `unreal.load_asset()`），查不到才回退 Cube。
  - 回读证据：每图结果 `rebuild_real/<map>.json`（或 `rebuild/<map>.json`）里 `sm_engine` / `sm_placeholder` / `sm_remap` 计数。
- **灯光**：RectLight / PointLight / SpotLight / DirectionalLight / SkyLight / ExponentialHeightFog 按原 actor 重建，
  逐属性写回（Intensity、LightColor、AttenuationRadius、SourceWidth/Height、Inner/OuterConeAngle、BarnDoor*、Temperature、
  Mobility、CastShadows、IndirectLightingIntensity 等；snake_case 映射 + 类型转换；失败计数 `prop_fail`）。
- **PlayerStart**：`other` 中 cls=PlayerStart 的 actor 用 `unreal.PlayerStart` 重建。
- **导航**：每张有几何的图放一个 `NavMeshBoundsVolume` 覆盖可建 mesh 的 bbox（±1200，中心对齐），并执行
  `RebuildNavigation` 控制台命令（仅记录 `nav_rebuild_cmd=1`，**未验证 navmesh 真的生成**）。
- **未重建**：BlockingVolume / NavMeshBoundsVolume（原图）/ PostProcessVolume / ReflectionCapture / Decal / SkeletalMeshActor /
  BP actor（玩法逻辑、蓝图组件）/ SkeletalMesh / 粒子 / 流送子关卡合并 / 材质贴图重连。详见 `coverage.tsv` 的 gaps。

## 真网格 remap（已实测，2026-12-19）

assets manifest：`<RE_ROOT>/out/assets_work/manifests/meshes.tsv`（`game_path` 无 `.Mesh` 后缀；`gltf` 相对 assets_work）。

```powershell
$aw = Join-Path $re "out\assets_work"
# a) 生成导入配置（只导地图真正引用的 632 个；dest 前缀 = /Game/Maps/LevelsRebuilt/Meshes）
python tools\levels\make_import_config.py --work-dir $wd --manifest "$aw\manifests\meshes.tsv" --assets-root $aw `
  --dest-prefix /Game/Maps/LevelsRebuilt/Meshes --out $wd\import_config_all.json --remap-out $wd\mesh_remap_all.tsv
# b) 在**完整编辑器**里导入 glTF（需要 GLTFImporter 插件；用独立副本 PBLevels 避免占共享 DLL）
$env:PB_UE_PROJECT = "<独立工程副本目录>"
powershell -NoProfile -ExecutionPolicy Bypass -File tools\levels\run_ue_python.ps1 `
  -Script tools\levels\import_meshes_in_ue.py -Config $wd\import_config_all.json `
  -ExtraPlugins "EditorScriptingUtilities,GLTFImporter" -Project "$env:PB_UE_PROJECT\ProjectBoundary.uproject" `
  -Log $wd\ue_import_all.log -TimeoutSec 2700
# c) 从导入结果生成 remap（1264 行 = ref + base 双 key）
python tools\levels\make_remap_from_import.py --work-dir $wd
# d) 真网格重建（分批；--results-subdir rebuild_real 保留 Pass1 结果）
python tools\levels\make_rebuild_config.py --work-dir $wd --remap $wd\mesh_remap.tsv `
  --results-subdir rebuild_real --log-name rebuild_real_run.log --range 1:30 --out $wd\rebuild_config_real_1_30.json
powershell ... run_ue_python.ps1 -Script tools\levels\rebuild_in_ue.py -Config $wd\rebuild_config_real_1_30.json `
  -Project "$env:PB_UE_PROJECT\ProjectBoundary.uproject" -Log $wd\ue_rebuild_real_b1.log
# e) 把副本 Content/Maps/LevelsRebuilt（umap + Meshes）拷回目标工程；重跑 make_coverage.py
```

实测：632/632 glTF 导入成功（429s）；632 个导入 StaticMesh 245 MB，落 `Content/Maps/LevelsRebuilt/Meshes/...`
（glTF 导入器生成嵌套资产 `<dest>/<dest_name>/0_<dest_name>`；`import_meshes_in_ue.py` 从 `imported_object_paths` 找 `StaticMesh`）。
全量 15,602 可建项 → 13,801 remap 真网格 + 1,636 引擎形状 + 165 占位（8 个缺 mesh 引用）。
**未做**：材质/贴图重连（导入只产 mesh；`OverrideMaterials` 未映射）。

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
