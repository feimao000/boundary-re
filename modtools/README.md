# Boundary Mod Toolkit（BML 加载器 / BMM 制作器）

> [!WARNING]
> **早期实验阶段**：加载器和制作器只做过基本流程验证，**不具备持续开发/长期维护能力**，
> 接口与文件格式可能随时变化；**实际对局（使用新武器进入对局）未测试**。
> 仅验证到：制作器产出测试武器 NOVA-02 → 加载器部署 → 图鉴/干员界面可见且已解锁。

配套《边境》(Boundary, UE 4.27.2, Build 14530908) 的 mod 管理 + 制作工具。
Python 3 + Tkinter，无需安装额外 GUI 库。

## 目录结构

```
modtools/
  core/      共享核心：exe 补丁、pak 打包/签名、manifest、mod 部署、BRT 探测、配置
  bml/       Boundary Mod Loader（启动器）
  bmm/       Boundary Mod Maker（制作器）
```

运行（源码方式，在仓库根目录）：

```powershell
python -m modtools.bml
python -m modtools.bmm
```

## BML 加载器

- 自动/手动选游戏目录（含 `ProjectBoundary` 的那个，例如 `boundary-game`）
- 检测 exe 状态：原版 / 挂载补丁 5 处 / HasItem 补丁（自动 SHA256 校验原版）
- 一键补丁 / 还原（自动备份 `ProjectBoundarySteam-Win64-Shipping.exe.orig`）
- `mods/` 列表：双击启用/禁用 → 点「应用部署」把启用的 mod 拷成
  `Content/Paks/pakchunk<chunk>-WindowsClient.pak`(+`.sig`)
- BRT 联动：自动探测 BRT 目录（含 `BRT.exe`）、检测社区环境 `Payload.dll` 是否已装、
  一键启动 BRT；也可直接启动游戏（带 `-LogicServerURL`）
  - BRT（Boundary Resurrection Toolkit）仓库：https://github.com/teacateet/BoundaryToolbox

### mod 的形态

`modtools/mods/<id>/` 下：
- `manifest.json`（`id` / `name` / `version` / `chunk` / `paks`）
- `<id>.pak` + `<id>.sig`

chunk 默认 1000（官方 pak 是 0~6），多个 mod 不能同 chunk。

## BMM 制作器

需要：UE 4.27.2 编辑器、一个装了本仓库 `ue/Source` 的 UE 工程、原始表素材目录、
原始 `DefaultEngine.ini`、repak。

流程按钮：
1. 「保存配置」：填好 UE4Editor-Cmd.exe、UE 工程目录、原始表目录、原始 ini、repak
2. 「恢复原始表到工程」
3. 填「新增武器模板」表单（ID / 抄自哪把 / 显示名 / 描述 / 配额 / 角色 / 选项）
4. 「生成 spec + commandlet」→ 写 `<工程>/Saved/PBNewWeaponSpec.json` 并跑 `-run=PBNewWeapon -Spec=...`
5. 「Cook」
6. 「打包 + 签名 → mods/」：从 cooked 取固定表文件列表 → stage → repak → sign → 写 `mods/<id>/`
   （也可以直接「一键全部」）

### 新增武器模板字段（spec JSON）

| 字段 | 含义 |
|---|---|
| `id` | 新武器 ID（行名，如 `NOVA-02`） |
| `source` | 抄哪把武器（如 `GSW-AR`） |
| `display_name` / `description` | 显示名 / 描述（写入 StringTable `ITEM_WEAPON_<id>.NAME/DESCRIPTION`） |
| `quota` | 配额 |
| `roles` | 给哪些干员（加 `<ROLE>_<id>` 到 ItemType/Redirection/WeaponScope） |
| `add_hidden_weapons` | WeaponScope 里顺便补 3 把隐藏武器 |
| `add_progression_weapon` | 复制 `<source>_*` 成长线行到 `<id>_*` |
| `add_progression_item` | 实验性的解锁条件表改动（默认关） |
| `add_part_slot_painting_scope` | 补 `DT_WeaponPartSlotPaintingScope` 行 |

### commandlet

`ue/Source/ProjectBoundary/PBNewWeaponCommandlet.cpp` 已参数化：
`UE4Editor-Cmd.exe <uproject> -run=PBNewWeapon -Spec=<json> -stdout -log -unattended -nosplash`
（不带 `-Spec` 时用默认参数 = NOVA-01）。
需要模块依赖 `Json`（`ProjectBoundary.Build.cs` 已加）。

## 注意

- 已知：新武器 → UI 显示“未解锁”。根因是客户端 `HasItem` 查默认 `OwnedItems` 清单；
  加载器的「HasItem 补丁」可解（副作用：所有物品都视为已拥有）。
- 12 字节挂载补丁是自签 pak 能挂载的前提（5 处验签旁路）。
- 配置/状态文件：`modtools/config.json`、`modtools/state.json`（都在 `.gitignore` 里）。
