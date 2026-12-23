# Boundary 逆向工程（辅助工具与文档）

《边境》(Boundary, UE 4.27.2, Steam Build 14530908) 的逆向/改模研究项目。
本仓库只包含**我们自己写的**工具、脚本、UE 命令源码、文档与补丁工具；
**不含游戏本体、反编译产物、解包资源、数据表**（这些属于原作的版权内容，且体积很大）。

> 仅用于学习、研究与互操作性；请自备正版游戏；与开发商/发行商无关。

> **文档入口：[`docs/README.md`](docs/README.md)** · 现状一页纸：[`docs/STATUS.md`](docs/STATUS.md) · 方向：[`docs/ROADMAP.md`](docs/ROADMAP.md)

> [!WARNING]
> **项目状态：早期实验阶段（不保证可用）**
> - 新增武器（NOVA-01 等）**只验证到图鉴/干员界面可见、可选中、不再“未解锁”**；
>   **实际对局（进入对局、使用新武器）我们未实测**（用户经验：走 BRT 时可在对局使用，只是不能改枪）。
> - `modtools/`（BML 加载器 / BMM 制作器）为早期阶段工具，只做过基本流程验证；
>   **不具备持续开发/长期维护能力**，接口与文件格式可能随时变化。
> - 可能存在 bug、不完整功能或数据冲突；请勿用于正式用途。

## 仓库内容

| 目录 | 内容 |
|---|---|
| [SceneBatch](tools/scene_batch/README.md) | 离线批处理 glTF / GLB 场景，修复贴图引用、展开 GPU 实例并检查导航路线。内置原创巡检关卡。 |
| `tools/` | 原创 Python 工具：pak 索引解析（`pakindex.py`）、uasset 解析（`uasset_parse.py` 等）、DataTable 读写（`datatable*.py`）、Blueprint 字节码提取与解码（`kismet_*.py`，含磁盘格式解码器 `kismet_ondisk.py`）、地址/符号处理、exe 补丁（`patch_unlock_hasitem.py`）、SDK→UE 头文件生成（`gen_ue_types.py`）等 |
| `ghidra/` | Ghidra 12.2 脚本（Java）+ 批处理：导入/函数边界/逐函数反编译/命名回填/导出 |
| `ue/` | UE 4.27 工程源码（`PBNewWeaponCommandlet`、`PBKismetDumpCommandlet`、`PBTypes.h`、Build/Target 文件）、`.uproject`、`DefaultEngine.ini` 示例 |
| `patches/` | exe 补丁与 pak 签名工具（`apply_patch.py`、`sign_pak.py` 等）、我们的 RSA-4096 密钥（`ours-key.xml`） |
| `modtools/` | **Boundary Mod Toolkit**：`core`（exe 补丁状态/打包签名/manifest/mod 部署/BRT 探测）、`bml`（Tkinter 加载器）、`bmm`（Tkinter 制作器：打包器 + 新增武器模板） |
| [mock](mock/README.md) | 本地服务端联调（mock 模式）一键测试：起 metaserver + seed DS 池 -> 重编译客户端 online smoke -> 解析报告出 PASS/FAIL；客户端在线栈改动同步/编译自动化见 `mock/apply_client_mods.ps1`。 |
| `metaserver/` | 本地 meta 服务器（Node.js，改写自上游 ProjectRebound，见其 `LICENSE.txt` 为 AGPL-3.0）、proto 定义、Web 控制页 |
| `docs/` | **全部文档（入口 [`docs/README.md`](docs/README.md)）**：现状 `docs/STATUS.md`、方向 `docs/ROADMAP.md`、主线 `docs/k2/`、支线 `docs/side-lines/`、参考 `docs/reference/`、历史 `docs/archive/` |
| `thirdparty/` | 第三方工具清单与获取方式（不放二进制） |

## 重要发现（简）

- 游戏 pak 规范：`.pak` 索引 AES-256-ECB 加密，数据段明文；包 magic 大端 `C1 83 2A 9E`。
- 自制 pak 需要 `.sig` RSA-4096 PKCS#1 v1.5 SHA-1 签名；签名语义/格式见 `docs/side-lines/pak-signing/branch-package/SIG_FORMAT.md`。
- 改游戏资源走 UE4.27 编辑器 cook 链路（`docs/side-lines/nova-01/editor-pipeline.md`）。
- Blueprint 的"磁盘字节码"和编辑器内存态不同：`FField*` 序列化为 `FFieldPath`（TArray<FName>+owner 包索引），
  对象引用为 4 字节包索引（见 `tools/kismet_ondisk.py` 与 `docs/side-lines/nova-01/weapon-add-progress.md` 第二十一节）。
- 新增武器"未解锁"的根因：`PBItemCSTM_Base` 的控件刷新处 `bIsLocked = !HasItem(ItemId)`，
  而 `HasItem` 查 `Armorys.OwnedItems` 内存清单（不含新 ID）；最终用 exe 补丁把 `HasItem` 改成恒真解决
  （见 `docs/side-lines/nova-01/delivery.md`）。

## 快速开始

只验证本地服务通信时，按 [本机复验步骤](metaserver/README.md) 运行即可。其余工作需要的外部工具和数据见 [复现指南](REPRODUCE.md)。

0. **路径约定**：仓库根 = 工作区根；生成物放 `out/`、`work/`、`_handoff/`、`thirdparty/`；外置路径用环境变量
   （`RE_ROOT` / `BOUNDARY_GAME_DIR` / `UE427_ROOT`），各脚本的适用范围见 `REPRODUCE.md` §0。
1. 自备游戏（Steam Build 14530908），核验 exe SHA256（`docs/reference/project-report.md`）。
2. 按 `docs/` 的阶段报告准备环境（UE 4.27.2、Ghidra 12.2、Python 3.12 + 依赖、Node.js）。
3. 用本仓库工具重新生成被排除的衍生数据（反编译、SDK、数据表、kismet 语料等）。
4. 编译 `ue/` 工程里的 commandlet（`ue\ProjectBoundary.uproject`）；cook 资产；repak 打包；`patches/sign_pak.py` 签名；部署。
   或直接用 `python -m modtools.bmm`（制作器）与 `python -m modtools.bml`（加载器）。
5. 需要解锁新武器时运行 `tools/patch_unlock_hasitem.py`（会校验版本并备份原 exe）。

## 状态

**当前进度见 [状态记录](docs/STATUS.md)**。各轮测试范围见 [分轮记录](docs/k2/progress.md)。

- 第 35 轮记录了 UE 4.27 编辑器目标构建和 `-world -lp` 命令行测试。按 [UE 工程说明](ue/README.md) 可复验对应模式。仓库不含作者工作区的 `Content/`，该轮结果未覆盖 PIE 和实际对局。
- 支线：pak 签名 / NOVA-01 / metaserver / 无头 / modtools 见 [`docs/side-lines/README.md`](docs/side-lines/README.md)。
- 方向：fwk 框架仓库与两条工具产品线见 [`docs/ROADMAP.md`](docs/ROADMAP.md)；**fwk 仓库已建**：https://github.com/feimao000/boundary-fwk（2026-12-19 骨架，工具尚未迁入）。
- 旧快照/旧阶段/流水账在 `docs/archive/`（不再更新）。

## 相关项目 / 致谢

本项目的加载器（BML）与以下工具箱联动；也感谢这些上游社区项目：

| 项目 | 说明 |
|---|---|
| [teacateet/BoundaryToolbox](https://github.com/teacateet/BoundaryToolbox)（BRT） | Boundary Resurrection Toolkit：Steam《边境》非官方 Windows 工具箱（本机人机/联机房间/托管档案）。BML 的 BRT 联动对象。 |
| [STanJK/ProjectRebound](https://github.com/STanJK/ProjectRebound) | 本仓库 `metaserver/` 的上游（本地 meta 服务器实现，AGPL-3.0）。 |
| [STanJK/BoundaryMetaServer](https://github.com/STanJK/BoundaryMetaServer) | 服务器相关上游参考。 |
| [STanJK/rust-boundary-tool-box](https://github.com/STanJK/rust-boundary-tool-box) | BRT 的工具箱基底（Rust/Slint 界面）。 |

## 许可

- 本仓库中**我们自己写的代码与文档**：MIT（见 `LICENSE`）。
- `metaserver/` 为改写自上游 ProjectRebound 的 AGPL-3.0 衍生作品（保留其 `LICENSE.txt`；若分发需遵守 AGPL-3.0）。
- 第三方工具/库：见 `thirdparty/README.md` 及各自许可证。
