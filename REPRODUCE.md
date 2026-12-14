# 复现指南（REPRODUCE）

本仓库不含版权内容（游戏本体、反编译源码、SDK、数据表、解包资源），
但**所有能重新生成它们的脚本都在这里**。下面是完整链路。

## 0. 前提

- 自备《边境》(Boundary) 正版游戏，Steam Build 14530908
  - 主 exe: `ProjectBoundarySteam-Win64-Shipping.exe`
  - 大小 102,362,112 B，SHA256 `181C49FFB522B3EB01014C84FD9D3A2A5C0B66AE80A6A6ADDFF4BDD6F8125843`
  - 校验脚本/清单见 `patches/` 与 `docs/PROJECT_REPORT.md`
- 环境：Windows x64、Python 3.12（capstone、pefile、pycryptodome 等）、
  UE 4.27.2（`C:\Users\<你>\Epic Games\UE_4.27`）、Ghidra 12.2 + JDK、Node.js（跑本地 meta 服务器）、
  repak（V11 打包，见 `thirdparty/README.md`）
- 本仓库脚本里有些写死的本机路径，已用占位符 `C:\Users\USER\...` 表示（`USER` = 你的 Windows 用户名）。
  复现前请把 `USER` 替换成你自己的用户名（例如 `C:\Users\Alice\Desktop\Daily\RE`）。
  涉及：`tools/`、`ghidra/` 的批处理、`docs/` 里的示例路径。

## 1. 解包 / 分析（可选）

- pak 索引解析：`tools/pakindex.py`（V11 index AES-256-ECB；数据段明文）
- uasset/uexp 解析：`tools/uasset_parse.py`、`uasset_names.py`、`uasset_exports.py`
- DataTable 读写：`tools/datatable.py`、`datatable_parse.py`、`datatable_write.py`、`datatable_probe.py`
- 批量扫描：`tools/scan_paks*.py`、`scanpak*.py`

## 2. 反编译 / 符号 / SDK

- Ghidra：`ghidra/` 下脚本 + `run_*.bat`（导入 → 函数边界 `.pdata` → 逐函数反编译 → 命名回填 → 导出）
- SDK：用 Dumper-7 从游戏生成（本仓库不含 SDK），放到 `_handoff/01-sdk/` 形态；
  `tools/gen_ue_types.py` 会把它转成 UE 头文件（**`ue/Source/ProjectBoundary/PBGenerated.h` 被 .gitignore 排除，需自己生成**）

## 3. Blueprint 字节码

- 提取：`tools/kismet_extract.py`、`kismet_extract_file.py`、`scanpak3.py`
- **磁盘格式解码器**：`tools/kismet_ondisk.py`（`FField*`→`FFieldPath`、对象引用→4 字节包索引）
- 其它：`kismet_disasm*.py`、`kismet_dp.py`、`kismet_recursive.py`

## 4. 自制 pak：签名与部署

- 给游戏 exe 打 12 字节补丁（换公钥/验签旁路）：`patches/apply_patch.py`（先校验 SHA256）
- 打包后签名：`python patches/sign_pak.py <pak> --key patches/ours-key.xml`
- 验签/部署：`patches/verify_sig.py`、`patches/verify_deploy.py`、`patches/deploy.ps1`
- 格式与补丁语义：`docs/branch-package/SIG_FORMAT.md`、`PATCHES.md`、`docs/docs_toc_findings.md`、`docs/docs_sig_findings.md`

## 5. 编辑资源（UE 4.27）

- 工程：`ue/`（`.uproject`、`Source/`、`DefaultEngine.ini`）
- 参考 `docs/docs_EDITOR_PIPELINE.md`：
  - 建 `C:\UEProjects\ProjectBoundary`（本地短路径），把 `ue/Source` 等拷进去
  - 把解包出来的 `Content/GameData/...` 需要的表放进去
  - Build：`Engine\Build\BatchFiles\Build.bat ProjectBoundaryEditor Win64 Development <uproject>`
  - 新增武器：`UE4Editor-Cmd.exe <uproject> -run=PBNewWeapon -stdout -log -unattended -nosplash`
  - Cook：`UE4Editor-Cmd.exe <uproject> -run=cook -targetplatform=WindowsNoEditor -cookall -unversioned ...`
    （cook 前把 `Content\UI` 挪走，否则可能失败）
  - 用 repak 打包 + `sign_pak.py` 签名 + 部署到游戏 `Content\Paks\pakchunk1000-WindowsClient.pak`(+`.sig`)

## 6. 新增武器 NOVA-01

完整过程与踩坑见 `docs/docs_WEAPON_ADD_PROGRESS.md`（含第十九/二十/二十一/二十二节）与
`docs/docs_NOVA-01_交付说明.md`。核心改动表：
`DT_WeaponDefinition_Release`、`DT_ItemType`（7 行）、`DT_RawItemType`、`DT_WeaponDefinitionRedirection`、
`DT_CharacterDefinition_EarlyAccess` 的 `WeaponScope`、`DT_WeaponPartSlotPaintingScope`、
`DT_ProgressionItem`、`DT_Progression_Weapon`、StringTable、`DefaultEngine.ini` 的 scope 列表。

## 7. 解锁问题的最终补丁

新武器在 UI 显示“未解锁”是因为原生 `HasItem` 查的默认 `OwnedItems` 清单里没有新 ID。
把 `PBArmoryManager::HasItem` 入口（exe 偏移 `0x16CD3A0`）改成 `mov al,1; ret`
（`b0 01 c3`）即可让所有物品都判定为已拥有。工具：`tools/patch_unlock_hasitem.py`。
原版 exe 备份：exe 同目录 `.orig` 与 `work/exe_backup_shipping_original.exe`（不在仓库内）。

## 8. 本地 meta 服务器

`metaserver/`（Node.js）。需要 `npm install`，并在 `metaserver/game/definitions/` 放入
由数据表导出的 JSON（本仓库不含，按 `docs/docs_STAGE_F_METASERVER.md` 生成）。
启动：`node index.js`。客户端：`ProjectBoundarySteam-Win64-Shipping.exe -LogicServerURL=http://127.0.0.1:8000`。

## 9. 验证点（对照是否复现成功）

（另有 `modtools/` 工具链：`python -m modtools.bml` 加载器、`python -m modtools.bmm` 制作器，见 `modtools/README.md`；已实机验证：制作器产出测试武器 NOVA-02 → 加载器部署 → 图鉴/干员界面可见且已解锁。）


- 全量函数 306,465（`.pdata` 边界）
- 符号 ~19,213 条；命名回填 18,433 个函数
- 反编译 306,465/306,465；kismet 语料 3,652 函数、97.9% 可解
- 图鉴武器 23 把（含 NOVA-01 与 3 把隐藏武器 RU-KP9/RU-PTRD/RU-TP82）
- NOVA-01 在干员界面可选中、不再“未解锁”（exe 补丁后）
