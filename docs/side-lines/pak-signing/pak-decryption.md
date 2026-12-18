# pak 解密 — AES 密钥与资产提取指南

> 状态：**已验证可用**（2026-12-16，repak v0.2.3 实测 13/13 pak 全部解密成功）
> 密钥出处：`docs/side-lines/pak-signing/toc-findings.md`（12/12 轮实测——当时已用该密钥解出 pakchunk5 的 TOC，熵 7.95→4.59，明文路径可读）

## 1. AES 密钥

| 用途 | 密钥 |
|---|---|
| **正式版（当前 Build 14530908）** | `3E7BD41F8400267816B5949C2C19B300200F4CC256C39D6252C06F53D5231F6E` |
| 旧版（23 年前的 build，备用） | `2AD908A6BE1F5BFAF35B1CAE0FB49D9AC53E971B4C280CC0948E5A1A716EB603` |

- 算法：AES-256-ECB（无 IV），标准 UE4 pak V11 index 加密。
- repak 接受裸 hex（可不带 0x 前缀）。

## 2. repak 常用命令

```powershell
$repak = "thirdparty\repak\repak.exe"   # 相对仓库根
$key   = "3E7BD41F8400267816B5949C2C19B300200F4CC256C39D6252C06F53D5231F6E"
$paks  = "$env:BOUNDARY_GAME_DIR\ProjectBoundary\Content\Paks"   # 设 BOUNDARY_GAME_DIR，或改成你的游戏目录

# 查看信息（不需 key）
& $repak info "$paks\pakchunk0-WindowsClient.pak"

# 列出文件（需 key，验证解密是否成功）
& $repak --aes-key $key list "$paks\pakchunk0-WindowsClient.pak"

# 解包（含目录过滤）
& $repak --aes-key $key unpack -q -i "ProjectBoundary/Content/Online" -o OUT_DIR "$paks\pakchunk0-WindowsClient.pak"
```

- `-i` 过滤匹配 list 输出里的路径（不含 `../../../` 前缀）。
- 注意 fpak info：`encrypted index: true`, `encrytion guid: 000...0`, `path hash seed: 8B887D3E`。

## 3. 全部 pak 清单（已生成，见 `out/paklists/*.txt`）

| pak | 条目数 |
|---|---|
| pakchunk0 | 36818 |
| pakchunk1 | 3096 |
| pakchunk2 | 11991 |
| pakchunk2optional | 1 |
| pakchunk3 | 4550 |
| pakchunk4 | 9271 |
| pakchunk5 | 1337 |
| pakchunk6 | 3023 |
| pakchunk1000 | 25 |
| pakchunk1001 | 1377 |
| pakchunk1002 | 1495 |
| pakchunk1003 | 1387 |
| pakchunk1004 | 898 |

## 4. 关键资产分布（联机逆向相关）

### 已排除
- `Blueprints/GameEngin/PB_GameInstance.uasset`（5.2KB）——**空壳**：只有 BGM 播放、加载屏、水印、
  HostHasLeft/手柄断连警告框。没有任何 lobby/party/session 逻辑。
- 全部 pak 中**没有**按名字命名的 Session/Presence/Beacon/Travel 蓝图 → 印证"beacon 未链接、
  lobby 会话逻辑在 native（PBLobbyManager 等）"的既有结论。

### `Content/Online/` 目录树 = 游戏框架 BP（已提取到 `out/bp_extract/`）
- pakchunk0：PBGameMode_Range/Tutorials、PBGameStateMenu_BP、PBGameState_Range/Tutorials_BP、
  PBLocalPlayer_BP、PBPlayerState_BP、PBPlayerController_Menu/Range_BP、PBTeamManager_BP
- pakchunk2：**PBGameMode_BP（基础）**、PBGameMode_Menu_BP、**PBGameState_BP（基础）**、
  各玩法模式变体（Rush/Conquest/CapFlag/Capture/Purge/Hardcore/SpecOps/...）

### `PBGameState_BP`（13.4KB，唯一有实料的框架 BP）— 对局状态机
name table 实证的状态机入口：
```
K2_StartWaitingToJoin        ← 等待加入阶段（调用 UpdateGameServerJoinability）
K2_StartCountdownToStart
K2_StartMatchIntro
K2_StartRoleSelection
K2_RoundHasStarted / K2_RoundHasEnded
K2_StartMatchEnding / K2_StartShowingMatchResult
K2_UpdateTeamMemberInfo
InChangeToState (自定义事件) + PBGameStateChangedEvent
ServerInit / ClientInit + IsDedicatedServer 分支
UpdateGameServerJoinability   ← BP 内直接调用（与 diag 反射实验对上了）
"Prohibit Players from Joining the Match"（字面量，TryToProhibitPlayersFromJoiningTheMatch）
```
- 菜单局三件套（PBGameMode_Menu_BP / PBPlayerController_Menu_BP / PBGameStateMenu_BP）
  全是薄壳：天空调色、BGM、输入模式、黑屏渐变、靶场入口。**菜单/组队 lobby 逻辑确认在 native。**

## 5. 结论与定位

1. BP 层拥有的是 **进局后的对局状态机**（WaitingToJoin→Countdown→Intro→RoleSelection→Round→Result）。
2. **assignment（开局分配）消息的构造不在 BP 里** —— 在 native lobby 代码。
   下一步静态逆向对象是 native 侧（Ghidra），BP 字节码用于理解状态机时机（何时调 joinability、何时广播状态）。
3. UE-Explorer 打开方式：加载 `out/bp_extract` 下的提取目录即可反汇编 K2 字节码。

## 6. UE-Explorer 运行注意（2026-12-16 实测）

- **必须右键"以管理员身份运行"**（实测结论）。exe manifest 本身是 asInvoker，
  但在受限的 token 下直接跑会崩（LogManager 写 `%APPDATA%\EliotVU\UE Explorer\...\Log.txt`
  抛 UnauthorizedAccessException，静态构造失败即退）。
- 用 pwsh 的 Start-Process 拉起同样崩（子进程拿到的是未代理的受限 token，写不了 Roaming）。
- 预创建目录/Log.txt 也救不了（open-for-write 同样被拒）。
- 唯一可行路径：**从 Explorer 以管理员启动**，启动后用 UIA 操作。
- 若对提权窗口的 UIA 操作被 UIPI 拦截 → 回退：Python 手写 K2 字节码解析器（离线解析 uexp）。
