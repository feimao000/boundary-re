# 复现指南（REPRODUCE）

本仓库不含游戏本体、反编译源码、SDK、数据表和解包资源。各项工作需要的外部输入不同。
只想确认本地服务能收发消息时，可以直接看第 8 节，无需准备游戏或 UE。
UE 工程中已有手工维护的生成头文件，重新生成的限制见 [工程说明](ue/README.md)。
文档入口见 [`docs/README.md`](docs/README.md)；当前状态见 [`docs/STATUS.md`](docs/STATUS.md)。

## 0. 前提与路径约定

- 自备《边境》(Boundary) 正版游戏，Steam Build 14530908
  - 主 exe: `ProjectBoundarySteam-Win64-Shipping.exe`
  - 大小 102,362,112 B，SHA256 `181C49FFB522B3EB01014C84FD9D3A2A5C0B66AE80A6A6ADDFF4BDD6F8125843`
  - 校验脚本/清单见 `patches/` 与 `docs/reference/project-report.md`
- 环境：Windows x64、Python 3.12（capstone、pefile、pycryptodome 等）、UE 4.27.2、Ghidra 12.2 + JDK、
  Node.js（跑本地 meta 服务器）、repak（V11 打包，见 `thirdparty/README.md`）

### 路径约定（clone 后直接可用；没有写死的绝对路径）

**仓库根 = 默认工作区根**（`RE_ROOT` 可覆盖）。文档默认从仓库根目录执行命令；单独运行子目录中的脚本时，请核对它使用的工作目录。

| 路径 | 用途 | 是否入库 |
|---|---|---|
| `out/` | 反编译 / 符号 / SDK 衍生 / kismet / 中间产物 | 不入库（.gitignore）|
| `work/` | Ghidra 工程、临时、备份 | 不入库 |
| `_handoff/` | 手工放置的输入：`01-sdk/`（Dumper-7 SDK）、`06-exe/ProjectBoundarySteam-Win64-Shipping.exe` 等 | 不入库 |
| `thirdparty/` | 第三方工具（Ghidra / JDK / repak / …，见 `thirdparty/README.md`）| 不入库 |
| [ue/](ue/README.md) | UE 工程（`.uproject` + `Source/` + `Config/DefaultEngine.ini`） | 源码和默认配置入库；`Content/`、`Saved/`、`Intermediate/`、`Binaries/` 不入库 |
| `tools/` `ghidra/` `patches/` `modtools/` `metaserver/` | 源码与脚本 | **入库** |

外置路径走环境变量（都有默认值，通常不用设）：

| 环境变量 | 含义 | 默认 |
|---|---|---|
| `RE_ROOT` | 工作区根 | 仓库根 |
| `BOUNDARY_GAME_DIR` | 游戏根目录（`ProjectBoundary\Binaries\Win64\…exe` 所在）| `<仓库>/../boundary-game` |
| `UE427_ROOT` | UE 4.27.2 安装目录（包含 Engine） | `%ProgramFiles%\Epic Games\UE_4.27` |
| `PB_UE_PROJECT` | 主工程目录或 .uproject（预检、smoke 和编辑器启动脚本）；资产工具使用独立 PBAssets 目录，勿全局共用 | 预检、smoke 默认 `ue/`；启动脚本优先外置工程，详见 [关卡说明](tools/levels/README.md) |
| `BRT_DIR` | BRT 相关外部文件（`ourmod.bin` 等）| `<RE_ROOT>/BRT` |
| `PB_CL` / `PB_DUMPBIN` / `PB_LLVM_OBJDUMP` | C 阶段编译对拍工具（可选）| `cl.exe` / `dumpbin.exe` / `llvm-objdump.exe`（PATH）|

- `RE_ROOT` 仅影响读取该变量的脚本；默认 = 仓库根。若指向别处（例如旧工作区 `../RE`），可用相对路径（相对**当前工作目录**）或绝对路径。
- Ghidra 批处理假定 `thirdparty/ghidra_12.2_PUBLIC`、`thirdparty/jdk-25.0.5.1+2`（按实际版本改 `ghidra/*.bat` 顶部即可）。
- 脚本里的 `C:\Program Files` 只是 `ProgramFiles` 环境变量取不到时的兜底系统路径，不是个人路径。

## 1. 解包 / 分析（可选）

- pak 索引解析：`tools/pakindex.py`（V11 index AES-256-ECB；数据段明文）
- uasset/uexp 解析：`tools/uasset_parse.py`、`uasset_names.py`、`uasset_exports.py`
- DataTable 读写：`tools/datatable.py`、`datatable_parse.py`、`datatable_write.py`、`datatable_probe.py`
- 批量扫描：`tools/scan_paks*.py`、`scanpak*.py`

## 2. 反编译 / 符号 / SDK

- Ghidra：`ghidra/` 下脚本 + `run_*.bat`（导入 → 函数边界 `.pdata` → 逐函数反编译 → 命名回填 → 导出）
- SDK：用 Dumper-7 从游戏生成（本仓库不含 SDK），放到 `_handoff/01-sdk/` 形态；
  `tools/gen_ue_types.py` 把它转成 UE 头文件。**`ue/Source/ProjectBoundary/PBGenerated.h` 已在仓库里**
  （含第 40 轮基类修订）。构建使用仓库版本；历史生成与补丁脚本不能重现全部手补，请勿在主工程上直接运行。

## 3. Blueprint 字节码

- 提取：`tools/kismet_extract.py`、`kismet_extract_file.py`、`scanpak3.py`
- **磁盘格式解码器**：`tools/kismet_ondisk.py`（`FField*`→`FFieldPath`、对象引用→4 字节包索引）
- 其它：`kismet_disasm*.py`、`kismet_dp.py`、`kismet_recursive.py`

## 4. 自制 pak：签名与部署

- 给游戏 exe 打 12 字节补丁（换公钥/验签旁路）：`patches/apply_patch.py`（先校验 SHA256）
- 打包后签名：`python patches/sign_pak.py <pak> --key patches/ours-key.xml`
- 验签/部署：`patches/verify_sig.py`、`patches/verify_deploy.py`、`patches/deploy.ps1`
- 格式与补丁语义：`docs/side-lines/pak-signing/branch-package/SIG_FORMAT.md`、`PATCHES.md`、
  `docs/side-lines/pak-signing/toc-findings.md`、`docs/side-lines/pak-signing/sig-findings.md`

## 5. 编辑资源（UE 4.27）

- [工程检查和构建](ue/README.md)：`python ue/project_check.py --project ue --source-only` 无需引擎；装好 UE 4.27.2 和 C++ 工具链后，`python ue/project_check.py --project ue --build --smoke all`。如果使用外部副本，把 `ue` 换成其目录并加 `--compare-source`。
- 参考 `docs/side-lines/nova-01/editor-pipeline.md`：
  - 直接用 `ue\ProjectBoundary.uproject` 当工程；若路径太长/含中文，可把 `ue\` 拷到本地短路径（如 `<你的目录>\UEProjects\ProjectBoundary`）
  - 把解包出来的 `Content/GameData/...` 需要的表放到 `ue\Content\...`
  - 新增武器：`%UE427_ROOT%\Engine\Binaries\Win64\UE4Editor-Cmd.exe ue\ProjectBoundary.uproject -run=PBNewWeapon -stdout -log -unattended -nosplash`
  - Cook：`UE4Editor-Cmd.exe <uproject> -run=cook -targetplatform=WindowsNoEditor -cookall -unversioned ...`
    （cook 前把 `Content\UI` 挪走，否则可能失败）
  - 用 repak 打包 + `sign_pak.py` 签名 + 部署到游戏 `Content\Paks\pakchunk1000-WindowsClient.pak`(+`.sig`)

## 6. 新增武器 NOVA-01

完整过程与踩坑见 `docs/side-lines/nova-01/weapon-add-progress.md`（含第十九/二十/二十一/二十二节）与
`docs/side-lines/nova-01/delivery.md`。核心改动表：
`DT_WeaponDefinition_Release`、`DT_ItemType`（7 行）、`DT_RawItemType`、`DT_WeaponDefinitionRedirection`、
`DT_CharacterDefinition_EarlyAccess` 的 `WeaponScope`、`DT_WeaponPartSlotPaintingScope`、
`DT_ProgressionItem`、`DT_Progression_Weapon`、StringTable、`DefaultEngine.ini` 的 scope 列表。

## 7. 解锁问题的最终补丁

新武器在 UI 显示“未解锁”是因为原生 `HasItem` 查的默认 `OwnedItems` 清单里没有新 ID。
把 `PBArmoryManager::HasItem` 入口（exe 偏移 `0x16CD3A0`）改成 `mov al,1; ret`
（`b0 01 c3`）即可让所有物品都判定为已拥有。工具：`tools/patch_unlock_hasitem.py`
（默认找 `<BOUNDARY_GAME_DIR>/ProjectBoundary/Binaries/Win64/...exe`，也可传路径参数）。
原版 exe 备份：exe 同目录 `.orig` 与 `work/exe_backup_shipping_original.exe`（不在仓库内）。

## 8. 本地 meta 服务器

在仓库根目录打开 PowerShell，建议使用 Node.js 24。下列命令使用锁文件安装依赖并启动临时服务，测试结束后自动退出。

```powershell
npm.cmd ci --prefix metaserver --omit=dev --ignore-scripts --no-audit --no-fund
npm.cmd test --prefix metaserver
```

成功时测试报告显示全部通过，失败数为 0。手动启动、监听地址和测试范围见 [本地服务说明](metaserver/README.md)。
装备相关功能另需 `metaserver/game/definitions/` 中的 JSON，本仓库未附带这些数据。基础通信测试不读取玩家存档，也不验证真实登录或对局。

## 9. 验证点（对照是否复现成功）

（另有 `modtools/` 工具链：`python -m modtools.bml` 加载器、`python -m modtools.bmm` 制作器，见 `modtools/README.md`；已实机验证：制作器产出测试武器 NOVA-02 → 加载器部署 → 图鉴/干员界面可见且已解锁。）


- 全量函数 306,465（`.pdata` 边界）
- 符号 ~19,213 条；命名回填 18,433 个函数
- 反编译 306,465/306,465；kismet 语料 3,652 函数、97.9% 可解
- 图鉴武器 23 把（含 NOVA-01 与 3 把隐藏武器 RU-KP9/RU-PTRD/RU-TP82）
- NOVA-01 在干员界面可选中、不再“未解锁”（exe 补丁后）
