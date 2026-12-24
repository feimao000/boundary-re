# mapgate：-game 客户端的地图内容门（Warehouse 主图 + 原路径子图）

日期：2026-12-24 20:1x（mapgate-v1）
结论一句话：**`Travel Failure: [PackageMissing]` 已消失；-game 客户端能加载 DS 在 NMT_Welcome 里指定的 `/Game/Maps/EA/Domination/Warehouse/Warehouse`，AlwaysLoaded 子图（Warehouse_Art_OP / SEQ/Warehouse_Sequence）随之加载，世界 up for play。但还没进对局**：随后服务器回放 25 个 actor 频道，客户端因缺 `/Game/...` 的零售 BP 包全部 `SerializeNewActor failed`，约 0.2s 后服务器下发 close → 客户端 `ConnectionLost` → 回 Entry。下一门 = 客户端缺 `/Game/...` BP 类（或需要把 net 路径重定向到 native recomp 类）。

证据（新）：
- 成功加载：`RE/out/netver/runs/mapgate_v2/client_new.log`（对照失败旧证据 `uniqid_v7_default`）
- 第一次（子图在 LevelsRebuilt 路径）也加载成功但被 close：`RE/out/netver/runs/mapgate_v1/`
- 构建/重建日志：`RE/out/netver/runs/mapgate_v2/evidence/`（= Daily `RE/out/levels_work/` 的 mapgate_build.log、rebuild_ea_run.log、rebuild_config_ea.json、rebuild_ea/*.json、ue_*.log）

## 1. 原版主图是什么（`umap.py` 直接解析 cooked `Warehouse.umap/.uexp`）

源：`C:\Users\33735\Desktop\Daily\RE\out\assets_work\repak_content\ProjectBoundary\Content\Maps\EA\Domination\Warehouse\Warehouse.umap`（9,222 B）+ `Warehouse.uexp`（32,297,501 B）+ `Warehouse_BuiltData.*`。
**它不是一个普通空容器：它是一张 Blueprint 地图**（Level Blueprint，`Warehouse_C`，uexp 32MB 是编译后的蓝图字节码 + 调试数据）。

20 个 export（`umap.Package` 读取，`RE/out/levels_work/_probe_wh_main.py`）：

| # | 类 | 路径 | 说明 |
|---|---|---|---|
| 18 | World | `Warehouse` | 世界 |
| 7 | Level | `Warehouse.PersistentLevel` | persistent；**没有任何 placed actor**（只有 LevelScriptActor + WorldSettings + Model + nav） |
| 17 | `Warehouse_C` | `Warehouse.PersistentLevel.Warehouse_C_2` | LevelScriptActor（BlueprintGeneratedClass）；ubergraph：`ReceiveBeginPlay` / `ReceiveEndPlay` / `OnResolutionSettingApply` / `ExecuteUbergraph_Warehouse` |
| 19 | WorldSettings | `Warehouse.PersistentLevel.WorldSettings` | `DefaultGameMode=/Game/Online/GameMode/BP_PBGameMode_Rush_PVE_Easy.BP_PBGameMode_Rush_PVE_Easy_C`（DS 用 `-mode=` 覆盖成 Normal） |
| 6 | FlyingNavigationData | `...FlyingNavigationData-FlyingAgent` | |
| 8,9 | **LevelStreamingAlwaysLoaded** | `WorldAsset` = `/Game/Maps/EA/Domination/Warehouse/Warehouse_Art_OP.Warehouse_Art_OP`、`/Game/Maps/EA/Domination/Warehouse/SEQ/Warehouse_Sequence.Warehouse_Sequence` | 2 张 |
| 10–13 | **LevelStreamingDynamic** | `WorldAsset` = `.../WarehouseT_MODE_Rush`、`.../Warehouse_MODE_Rush_PVE_Easy`、`.../Warehouse_MODE_Rush_PVE_Normal`、`.../Warehouse_MODE_Rush_PVE_Hard` | 4 张 |
| 14–16 | Model / NavModuleConfig / SceneComp | | |

`Warehouse_C` 的 import 表（61 条）里**没有 `LoadStreamLevel`**：只调用 `PBWorldManagerV2.FinishLoadSubLevel`（通过 `SubsystemBlueprintLibrary.GetWorldSubsystem(PBWorldManagerV2)` 拿到）、`PBOptions.RegisterOptionApplyers`、`GameUserSettings.GetScreenResolution`、`ExecuteConsoleCommand` / `GetConsoleVariableBoolValue`。
→ **主图本身不含玩法逻辑/几何**；动态子图（MODE）的加载由 native `PBWorldManagerV2` / 游戏模式驱动，level BP 只做「子关卡加载完成上报 + 分辨率选项」。
DS 实测（`ds_stdout.log`）：启动时 payload 强制加载所有 streaming level（`Warehouse_Sequence` / `Warehouse_Art_OP` / `WarehouseT_MODE_Rush` / `Warehouse_MODE_Rush_PVE_Easy/Normal/Hard`），日志里 `Streaming level loaded: Warehouse_Art_OP` 等，随后 `NetDriver created / Server is now listening`。

重建子图（`Content/Maps/LevelsRebuilt/...`）是 7 张独立编辑器图，无主图：`Warehouse_Art`/`Warehouse_Art_OP`=F4 原 cooked 网格+材质；`*_MODE_*`/`T_MODE`/`SEQ` 是 F1 实体骨架（重建后是空图）；**子图之间没有引用关系**，原版主图的 streaming 引用是唯一组合方式。

## 2. 做了什么

### 2.1 把 7 张 Warehouse 子图重建到**原版路径**（关键）
`Content/Maps/EA/Domination/Warehouse/{Warehouse_Art, Warehouse_Art_OP, WarehouseT_MODE_Rush, Warehouse_MODE_Rush_PVE_{Easy,Normal,Hard}, SEQ/Warehouse_Sequence}.umap`

用现成 Pass O 重建管线（不是复制 umap：内部 World 名/包名要跟路径一致）：
```
python tools\levels\make_rebuild_config.py --work-dir <Daily>\RE\out\levels_work --only Warehouse \
  --prefix /Game/Maps --remap <wd>\mesh_remap.tsv --apply-materials --prefer-original-mesh \
  --mesh-defaults <wd>\mesh_default_materials.json --results-subdir rebuild_ea \
  --log-name rebuild_ea_run.log --out <wd>\rebuild_config_ea.json --no-skip-existing
run_ue_python.ps1 -Script tools\levels\rebuild_in_ue.py -Config <wd>\rebuild_config_ea.json ...
```
注意 `--prefix` 是 **`/Game/Maps`**（rel 自带 `EA/...`）；填 `/Game/Maps/EA` 会生成 `/Game/Maps/EA/EA/...`。
结果 7/7 ok（44s，`rebuild_ea_run.log`）：
- Art_OP：`sm=471 + ISMC 18 groups/1157 instances + lights 125 + props 899/0 + nav=1`（=1628 件，与原导出对账一致；471+1157=1628）
- Art：`sm=394 + ISMC 18 groups/1145 instances + lights 121 + props 887/0 + nav=1`（1539）
- MODE/SEQ：空图 ok（与 F1 骨架一致，本来只有 PBTeamStart/WSWaypoint 等实体元数据，未重建 actor）

**修了 `tools/levels/rebuild_in_ue.py` 的 ISMC 调用**：`PBDeployISMBPLib.PBDeployISMInstances` 的签名已从 `(UStaticMesh, json)` 变成 `(FString MeshPath, json)`（当前 `ue/Source/ProjectBoundary/PBDeployISMBPLib.h`），旧调用报 `Nativize: Cannot nativize 'StaticMesh' as 'String'` → 17 个 ISMC group 全失败。现改为**先传 path 字符串、TypeError 再回退传对象**；重跑后 ISMC 正常。

### 2.2 造主图 `/Game/Maps/EA/Domination/Warehouse/Warehouse.umap`（新脚本）
`tools/levels/make_warehouse_main_map.py`：`EditorLevelLibrary.new_level('/Game/Maps/EA/Domination/Warehouse/Warehouse')` → 对 6 张子图 `EditorLevelUtils.add_level_to_world(world, path, LevelStreamingAlwaysLoaded|Dynamic)`（与零售主图一致的 2 AlwaysLoaded + 4 Dynamic，顺序也一致）→ `set_current_level_by_name('Warehouse')` → `save_current_level()`。
落盘 10,655 B 编辑器图（`umap.py` 复核）：exports = World + PersistentLevel + 2 AlwaysLoaded + 4 Dynamic + WorldSettings + nav/model；6 个 `WorldAsset` 全部是原路径 `/Game/Maps/EA/Domination/Warehouse/...`。
（额外默认 Brush/Model/Polys、WorldThumbnailInfo 是 new_level 自带的，无害；WorldSettings.DefaultGameMode 走项目 `GlobalDefaultGameMode=/Script/ProjectBoundary.PBGameMode`，客户端 net-client 不 spawn GameMode，`game=` URL 只影响服务器，故不影响。）

**为什么必须原路径（踩过的坑 / 引擎依据）**：`UNetConnection::UpdateLevelVisibilityInternal` → `ValidateLevelVisibility`：客户端上报的可见关卡包名如果在服务器不存在（既没 loaded package、不在服务器 streaming level 列表、磁盘也不存在）→ 直接 `Close()`（`NetConnection.cpp:1139`）。所以子图包名必须和服务器 streaming level 的 `WorldAsset` 完全一致 `/Game/Maps/EA/Domination/Warehouse/...`。v1 用 `/Game/Maps/LevelsRebuilt/...` 子图：地图也能 Load（2.31s），但仍被 close；v2 换原路径后地图 0.83s 加载、无任何 level 相关错误/关闭。（v1/v2 都卡在下面的缺失 BP 类。）

## 3. 实测（mapgate_v2，`RE/out/netver/runs/mapgate_v2/`）

harness：`RE/out/netver/mapgate_run.py`（= `netver_capture.py` 的 copy，改 terminal：忽略初始 Entry 的 `LoadMap: Took`/`Game class`，改认 `/Game/Maps/` 的 LoadMap 完成、TravelFailure 等；加 `--settle` 默认 30s；keylines 扩展）。`--mode direct --tag mapgate_v2 --settle 40`。

客户端关键行（`client_new.log`，去掉了逐条 PackageMap 噪音）：
```
[12.05.49:983] LogNet: Welcomed by server (Level: /Game/Maps/EA/Domination/Warehouse/Warehouse, Game: /Game/Online/GameMode/BP_PBGameMode_Rush_PVE_Normal.BP_PBGameMode_Rush_PVE_Normal_C)
[12.05.49:984] LogLoad: LoadMap: 127.0.0.1:17779/Game/Maps/EA/Domination/Warehouse/Warehouse?PlatformUniqueNetIDJsonString=Steam:76561198222833676?game=/Game/Online/GameMode/BP_PBGameMode_Rush_PVE_Normal...
[12.05.50:043] LogStreaming: Display: ULevelStreaming::RequestLevel(/Game/Maps/EA/Domination/Warehouse/Warehouse_Art_OP) is flushing async loading
[12.05.50:732] LogStreaming: Display: ULevelStreaming::RequestLevel(/Game/Maps/EA/Domination/Warehouse/SEQ/Warehouse_Sequence) is flushing async loading
[12.05.50:802] LogWorld: Bringing World /Game/Maps/EA/Domination/Warehouse/Warehouse.Warehouse up for play (max tick rate 0) at 2026.12.24-20.05.50
[12.05.50:817] LogLoad: Took 0.833134 seconds to LoadMap(/Game/Maps/EA/Domination/Warehouse/Warehouse)
```
→ **`PackageMissing` 不再出现**。加载期间有一批纹理/材质缺包 warning（`/Game/Environments/Env_General_Mat/Tex_Env_ORME_SKins_pack_10`、`/Game/Environments/GRiver/SpaceShuttle/Mat_Metal`、`/Game/Environments/MeshDecal/MatBP_MeshDecalNormal`、`/Game/UI/HUD_V3/...` 等 ~9 个，来自材质闭包；不影响 Load，但贴图/材质可能缺，后续渲染要对账）。

**下一门**（紧接地图加载后，~52.008 起 25 个 actor channel）：
```
LogNet: Warning: UActorChannel::ProcessBunch: SerializeNewActor failed to find/spawn actor. Actor: None, Channel: 2..24
LogUObjectGlobals: Warning: Failed to load '/Game/Blueprints/Pawns/PlayerController_BP': Can't find file.
LogNetPackageMap: Error: GetObjectFromNetGUID: Failed to resolve path. FullNetGUIDPath: [11]/Game/Blueprints/Pawns/PlayerController_BP
...（同样模式：PBPlayerState_BP、PBGameState_Rush_BP、BP_PBGameMode_Rush_PVE_Normal、PBCharacter_BP_Medic、WP_GSW_CAR、WP_GSW_MSP、PB_BurstVehicle_BP、PSXBaseHeatDetector_BP、PBMedStationLauncher_BP、BasicKnife、CatchingModule_BP、PlayerHUD_BP）...
[12.05.51:050] LogNet: UChannel::ReceivedSequencedBunch: Bunch.bClose == true. ChIndex == 0. ...
[12.05.51:051] LogNet: UNetConnection::Close: ... IsServer: NO, PC: NULL, Owner: NULL ...
[12.05.51:051] LogNet: NetworkFailure: ConnectionLost, Error: 'Your connection to the host has been lost.'
[12.05.51:065] LogNet: Connection failed; returning to Entry
```
缺的 13 个包（`Failed to load '<pkg>'` 去重）：
`/Game/Blueprints/Pawns/PlayerController_BP`、`/Game/UI/PlayerHUD_BP`、`/Game/Online/Player/PBPlayerState_BP`、`/Game/Online/GameState/PBGameState_Rush_BP`、`/Game/Online/GameMode/BP_PBGameMode_Rush_PVE_Normal`、`/Game/Gameplay/Character/PBCharacter_BP_Medic`、`/Game/Blueprints/WEAP/GSW_CAR/WP_GSW_CAR`、`/Game/Blueprints/WEAP/GSW_MSP/WP_GSW_MSP`、`/Game/Blueprints/EMU/PB_BurstVehicle_BP`、`/Game/Blueprints/Radars/HeatDetector/PSXBaseHeatDetector_BP`、`/Game/Blueprints/PackModules/MED/PBMedStationLauncher_BP`、`/Game/Blueprints/WEAP/MeleeWeapon/BasicKnife`、`/Game/Blueprints/SkillModule/CatchingModule_BP`（另有 `DefaultMediaTexture` 一个非致命）。

DS 侧（`ds_stdout.log`）到这一时刻是正常的：`Server is now listening` → `HEARTBEAT PlayerCount = 0,0,2` → `BRT-BOT-POD/KIT...`（Join 被接受、机器人已入场），即 **不是握手/登录被拒**；close 是 join 之后 ~0.2s 由服务器下发的（引擎里 `ServerUpdateLevelVisibility` 对不存在的包、或游戏逻辑/自定义 LibReplicate 在客户端 PC 等 actor 全部 spawn 失败时的反应；客户端没有本地 PlayerController → 也从未发过 ServerUpdateLevelVisibility；没有 NMT_Failure 日志）。待下一轮确认具体 kick 源。

## 4. 下一门的两条候选路（未做，留给 lead 定）

- **A. 把零售 BP 资产补进客户端 Content**：`RE/out/assets_work/repak_content/ProjectBoundary/Content/Online`（0.5MB/106 文件）、`Blueprints`（51MB）、`Gameplay`（0.6MB）、`UI/PlayerHUD_BP` 等按原 `/Game/...` 路径拷到 `C:\UEProjects\ProjectBoundary\Content\`。retail 是 cooked 资产，工程已有加载 cooked SM/材质先例（`cook.AllowCookedDataInEditorBuilds=1`），但 cooked **BP** 能否在 editor -game 加载、以及它 import 的 native UFUNCTION（例如 `PBWorldManagerV2.FinishLoadSubLevel` 当前 PBGenerated.h 没有）/父类闭包是否齐全，**未验证**；拷贝后还要对账闭包。
- **B. CoreRedirects → native recomp 类**：native recomp 的类名与零售 BP 类名一致（`APBGameState_Rush_BP_C`、`APBPlayerState_BP_C`、`APlayerController_BP_C`、`APBGameMode_Rush_BP_C` 等，在 `/Script/ProjectBoundary`）。可试 `[CoreRedirects]` 的 `PackageRedirects` / `ClassRedirects`，把 `/Game/Online/...` 等包/类映射到 `/Script/ProjectBoundary.*`。注意 PackageMap 对 *package* GUID 走 `LoadPackageAsync`（`AsyncLoading.cpp:5722` 会做 Type_Package redirect，但 `PendingAsyncLoadRequests` 以原 PathName 为 key，回调名是否一致需实测）；另外还有一批 `Blueprint` BP 类没有 native recomp。**未验证**。
- 即使 class 能 spawn，后面还有：本地 PlayerController 生成 → `ServerUpdateLevelVisibility`（子图包名已对齐）→ 子关卡动态加载（客户端 `UPBWorldManagerV2` 还是空壳 stub，没有 `FinishLoadSubLevel`；客户端主图 4 个 Dynamic 子图条目已在，`LoadStreamLevel` 可找到同名 streaming level）→ HUD/角色/武器 → 玩法状态机。**这些都在下一门之后**。

## 5. 复现 / 文件

- 新：`tools/levels/make_warehouse_main_map.py`（本次提交）
- 改：`tools/levels/rebuild_in_ue.py`（ISMC 调用签名兼容，先 path 后对象）
- 工程侧（不进 git，`C:\UEProjects\ProjectBoundary\Content\Maps\EA\Domination\Warehouse\`）：`Warehouse.umap`(新主图 10,655B) + 6 张重建子图（`SEQ/` 下 1 张）；`Content` 其它未动；原 `Content/Maps/LevelsRebuilt/EA/Domination/Warehouse/*` 保留未动（Pass O 版仍可用）。
- 复现：先 2.1 重建子图 → 再 `MAPGATE_SUB_BASE=/Game/Maps/EA/Domination/Warehouse run_ue_python.ps1 -Script tools\levels\make_warehouse_main_map.py`（注意：目标 `Warehouse.umap` 已存在时 `new_level` 会失败，需先删旧主图）→ `cd RE\out\netver; python mapgate_run.py --mode direct --tag <tag> --settle 40`。
  `run_ue_python.ps1` 需要 `UE427_ROOT=C:\Users\33735\Epic Games\UE_4.27`、`PB_UE_PROJECT=C:\UEProjects\ProjectBoundary`（`$env:ProgramFiles` 在本机为空 → 脚本默认路径找不到）。
- 探针：`RE/out/levels_work/_probe_wh_main.py`（原版主图 exports/props）、`_probe_newmain.py`（新主图 WorldAsset）。
