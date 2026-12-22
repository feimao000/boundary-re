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
| `make_coverage.py` | 合并 `export_index.tsv` + `rebuild_orig/*.json`（没有则 `rebuild_real` / `rebuild`）→ `coverage.tsv`（每图状态/还原程度/缺口）；`--rebuild-subdir/--out` 可切 |
| `make_report_appendix.py` | 用 `coverage.tsv` 重新生成 `RE/out/team/levels.md` 的 §6 汇总 + 附录 A 逐图清单 |
| `make_material_deps.py` | 材质/贴图依赖闭包（uasset import 表 BFS）+ 权威 slot 默认材质（`mesh_default_materials_slots.json`）+ `--copy-to` 拷贝到 UE Content |
| `nav_bounds.py` | 估算可玩区，检查已保存的导航范围是否适合加载 |
| `build_nav_in_ue.py` | 加载前检查导航范围，发起构建，等待编辑器 tick 并记录 Recast 实例 |
| `add_entities_in_ue.py` | 使用相同的加载前检查，补全体积、反射捕获、Camera、TextRender 和 PlayerStart |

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
- **路径与退出码**：`run_ue_python.ps1` 优先用 `-Project`，其次 `PB_UE_PROJECT`，两者支持目录或 .uproject 文件。均未指定时先查相邻 `UEProjects/ProjectBoundary/ProjectBoundary.uproject`，再用仓库 `ue/`。显式指定错误时不回退。进程正常结束时返回其退出码；超时返回 124。可用 `-WatchLog` 监视任务日志本次追加的完成标记，发现后给编辑器最多 2.5 秒正常退出；被强制结束不算成功。请用独立的追加式任务日志。
- **覆盖表**：`rebuilt` 要求结果明确为 `ok=true`、`saved=true`，且目标目录下对应的 .umap 文件非空。若工程使用自定义地图目录，请用 `--rebuilt-dir` 显式指定。文件存在并不证明位置、材质或寻路正确。
- **原生任务报告**：`PBDeployISM` 的 `-OutDir` 缺省为所选工程的 `Saved/PBDeployISM/`。保存失败、实例数不足或使用回退占位时不再标为成功；写报告失败也返回非零。请为每批任务指定独立报告目录，不能单凭旧文件判断本次成功。灯光仍单独记录为 `lights_pending`。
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
- **导航**：按实际放置的网格位置估算可玩区，保留每侧 1,200 cm 余量。范围过大时优先使用出生点周围的网格，无法定位出生点时尝试包含多数网格的中心区域。找不到合适范围时仍保存几何，结果中用 `nav_skip` 标明原因。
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

## 材质/贴图重连（Pass M/O，2026-12-19）

素材来自 assets：
- `manifests/material.tsv` / `textures.tsv` / `meshes.tsv`（glTF）
- **`manifests/mesh_default_materials_slots.json`**（cooked StaticMesh `static_materials` 权威 slot 顺序；`mesh_slot_materials.tsv` 可查 slot_name/n_lods）
- `repak_content/ProjectBoundary/Content` 里的原 Material/MIC/Texture2D（assets resave 过的原资产；SM 已恢复 cooked）

流程：
1. `make_material_deps.py --work-dir $wd --repak-content <repak>/ProjectBoundary/Content --material-manifest .../material.tsv --mesh-manifest .../meshes.tsv --defaults-json .../mesh_default_materials_slots.json [--only <substr>] [--copy-to <PBLevels>/Content]`
   - seeds = 所有 OverrideMaterials ref + 权威 default 槽材质；用 `umap.Package` 读每个 /Game 材质/贴图的 import 表做 BFS；闭包（全量 1941 existing / 11 absent）+ 拷贝 3882 文件 78.5MB。
2. 原 cooked mesh（推荐，Pass O）：把地图引用的 cooked StaticMesh（633 个 / 1,266 文件 / 1,398.6MB）从 `repak_content/.../Content/<rel>` 的 `.uasset+.uexp` 拷到 `<PBLevels>/Content/<rel>`；`rebuild_in_ue.py --prefer-original-mesh` 先 `unreal.load_asset('/Game/.../Mesh')`，成功计 `sm_orig`（带 LOD + 正确 static_materials），失败才 glTF remap。
3. `make_rebuild_config.py --prefer-original-mesh --apply-materials --mesh-defaults $wd\mesh_default_materials.json --remap $wd\mesh_remap.tsv --results-subdir rebuild_orig --log-name rebuild_orig_run.log --range 1:30 --out ...`（5 批）。
   - `apply_materials()`：对原 mesh 的每个 slot i：`raw = item["materials"]`（原 OverrideMaterials，index 对齐原 slot）；缺失/None 用 default 槽（`mesh_default_materials.json`）；`""`/None 跳；`comp.set_material(i, mat)`；`unreal.load_asset(base)` 缓存。
   - stats：`mat_from_override` / `mat_from_default` / `mat_load_fail` / `mat_overflow` / `mat_skip_none`。
- Pass M（仅对照）：glTF-imported mesh + `apply_materials`。**坑**：glTF slot 顺序 ≠ 原 slot（138/612 顺序不同）→ 按 index 套材质会错位；assets `mesh_default_materials_slots.json` 只对 cooked 原 mesh 保序。故 **原 cooked mesh 优先**，glTF 只 fallback。
- 全量结果：Pass O `13,810 orig + 1,636 engine + 156 placeholder`；材质槽 set 29,412（override 19,047 + default 10,365），load_fail 90、overflow 84、set_fail 0。
- 官方包本身缺：材质 3（`light_bright_cold_4`、`IFF_LightSolid_Red1_3`、`light_bright_blue_4`）；mesh 7（见 `RE/out/team/levels.md` §7）。
- A/B：`--prefix /Game/Maps/LevelsRebuilt_AB --results-subdir rebuild_ab --range 47:47` → Warehouse 原 mesh 版 `sm=1628 (engine 195 + orig 1433)`, mat ov 2394 + def 510, fail 22。

## 导航构建与旧地图复验

`Earth_LOGO_Shot` 的旧版导航范围包含遥远背景，加载时曾请求 1,073,741,824 个导航块。UE 在 `load_level` 返回前就可能自动构建，`wait_seconds` 仅控制显式构建之后的等待时间。

新建导航体积的各轴半长上限为 30,000 / 30,000 / 12,000 cm，包含余量。这是脚本的保守默认值，跨度更大的可玩区可能只覆盖一部分。检查重建结果中的 `nav_source`、`nav_center`、`nav_target_extent`、`nav_actual_extent` 和 `nav_outliers`。出现 `nav_skip` 时应先核对原因。已有地图不会随脚本更新自动缩小。

测试旧图时保留原配置中的网格、材质和任务设置，选择新的资产前缀及结果目录。以下示例使用已有导出和前文定义的 `$wd`，将两类场景输出到独立目录。需要沿用自定义的材质或网格参数时，在生成配置的命令里保留相应选项。

```powershell
$cfg = Join-Path $wd 'rebuild_nav_check.json'
python tools\levels\make_rebuild_config.py --work-dir $wd --only Earth_LOGO_Shot,Warehouse `
  --prefix /Game/Maps/NavCheck --results-subdir rebuild_nav_check --out $cfg
if ($LASTEXITCODE) { throw '配置生成失败' }
& .\tools\levels\run_ue_python.ps1 -Script tools\levels\rebuild_in_ue.py -Config $cfg -Log "$wd\ue_nav_check_rebuild.log"
if ($LASTEXITCODE) { throw '地图重建失败' }
& .\tools\levels\run_ue_python.ps1 -Script tools\levels\build_nav_in_ue.py -Config $cfg -Log "$wd\ue_nav_check_build.log"
```

直接复用生成的重建配置时，后续导航与实体步骤分别写入重建结果目录下的 `nav/` 和 `entities/`。单独的配置可指定 `rebuild_results_dir`，指向同一批地图的重建结果目录，保留相同的 `map` 和 `asset`。缺少重建记录时，只有未指定此目录且提供原始 `job.json` 路径的任务才能按旧版算法检查。仅含地图名和资产路径的旧配置需要补上 `rebuild_results_dir`。确认这些记录与当前资产对应，手工替换过地图后请重新生成记录。

导航和实体步骤在加载前跳过范围过大、记录不匹配或无法核实的地图，并继续下一张。没有导航体积的已验证地图可以补全实体。导航构建默认等待 25 秒，`cmd_ok` 表示控制台调用未抛错，`recast_found` 表示看到了 Recast 实例。寻路及实际覆盖范围仍需在编辑器中验证。

在仓库根目录执行 `python -B -m unittest discover -s tools/levels -p test_nav_bounds.py -v` 可在无 UE 环境下检查边界计算和模拟编辑器调用。

- 实测 WH：`LogNavigationDataBuild: UNavigationSystemV1::Build started... Building NavData: Name Default class /Script/NavigationSystem.RecastNavMesh agent radius 35.0; Build total 0.08s`；回读 .umap 多了 `RecastNavMesh-Default`（26,856B 导出）+ `NavigationSystemModuleConfig`。
- 回读：`python RE\out\levels_work\probe\verify_nav.py <umap>`。

## commandlet 产物后处理（材质/灯/PlayerStart，2026-12-22）

`PBDeployISMCommandlet`（C++，绕开 Python 无法构造 `FInstancedStaticMeshInstanceData` 的限制）重建的 6 张 CrossDot 大户图只落 ISM；材质、灯、PlayerStart 由 `apply_cmd_slots_in_ue.py` 在编辑器会话里补（一次会话顺序跑全部 job）：

1. 每张图 `load_level` → 枚举全部 `InstancedStaticMeshComponent`；
2. slot i 材质：export JSON 的 OverrideMaterials（`mat_valid` 过滤 `/Game|/Engine` 以外的引用，如 PersistentLevel 内联 MID）优先，回退 `mesh_default_materials.json`（cooked `static_materials` 权威槽序）→ `comp.set_material(i, mat)`；
3. export JSON 的 `kind=light`（Point/Rect/Spot/Directional/Sky/ExponentialHeightFog）逐属性 `set_editor_property`，`kind=other && cls=PlayerStart` spawn；
4. `save_current_level` + 每图统计 JSON（`results_dir/<map__>.json`）。

配置经 `-Config`（env `DSH_LEVELS_REBUILD_CONFIG`）：`{jobs:[{map,json,asset}], results_dir, defaults, bp_table, spawn_lights, spawn_playerstarts}`；`bp_table`= `ism_bp_mesh.json`（BP 模板网格 → 材质回退键）。实测（levels_work/apply_cmd，快照 `results_cmd_b3/`）：6/6 ok，ISM 94,990 实例 26/26 材质槽全设（ov 2 + def 24，fail/skip 0），灯 28、PlayerStart 4、灯光属性 159/0 fail。

- **坑（2026-12-22 修复）**：PowerShell `Set-Content -Encoding UTF8` 写的配置带 BOM，本脚本 `json.load(encoding="utf-8")` 在模块级即抛 `Unexpected UTF-8 BOM`——脚本不进 main、不写日志、不 quit_editor，编辑器空转到超时。所有 json 读点已改 `utf-8-sig`（与 `build_nav_in_ue.py` 一致），配置也可用无 BOM 写法。
- 这些图的 nav 需在 ISM 落盘**之后**跑（`build_nav_in_ue.py`，5/6 recast，Minifarm 空图 preflight 跳过）；顺序反了会在空壳上白跑。
- 共享工程同步：6 umap + `Mesh_St_Env_CrossDot_{75cm,1X1}` uasset/uexp（PBLevels 独有、umap 的 ISM 依赖）拷到 `ProjectBoundary/Content` 同相对路径；材质 `Inst_Atest_Prop_CrossDot*` 两工程已有。

## 共享工程整合（lead 批准 (a)）

- 共享 `C:\UEProjects\ProjectBoundary\Content`：5,955 文件/0.49GB → **11,187 文件/1.88GB**。
- 新增原路径（16 目录）：Benchmark, Blueprints, Characters, CustomizableGrid, Effects, Environments, Equipments, Materials, Meshes, Ornaments, Skin, StarterContent, Textures, Utilitys, Weap, Weapons（robocopy /E 从 PBLevels Content）；**未拷** UI（闭包里 28 个、14 个与旧 UI 重名）、Collections/Developers；**未删**共享原目录。
- `Content/Maps/LevelsRebuilt` 换成 Pass O 92 张（旧 glTF `Meshes/` 保留未引用）。
- `copy_orig_meshes.py`（probe）：把我们的 633 cooked SM 从 repak_content 拷到 PBLevels Content；旧 `copy_closure.py` 已并入 `make_material_deps.py --copy-to`。
- smoke 复核：拷贝后 `RESULT: 1 fail(s)`；回滚对照（临时移出新 16 目录）也 `RESULT: 1 fail(s)` → 非 levels 所致（疑 12:01 重编的在飞代码；见 report §8-14）。回滚时用 `Move-Item` 移到 `C:\UEProjects\_levels_hold` 再移回（同卷快）。
- 全量重建/回读仍只在 `PBLevels`（独立工程，不占共享 DLL）；共享工程只收 Content 资产与 maps，不跑全编辑器。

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
