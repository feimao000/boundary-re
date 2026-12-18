# 官方服务器 RPC 全量盘点（客户端视角，2026-12-15）

> 目标：复刻官方服务器的**功能语义**（非 1:1 二进制复刻），做成可公网部署的服务端，
> 不依赖"全在本机跑"的 BRT 形态。
> 方法：从游戏 exe 的 UTF-16 字符串提取全部 RPC 路径（客户端会调用的就是它的在线功能面），
> 与本地 meta 服务器（BoundaryMetaServer-main，BRT 发行版）已实现的 handler 对照。

## 数据来源与可信度

- 客户端面：`ProjectBoundarySteam-Win64-Shipping.exe`（Build 14530908）UTF-16 字符串，
  正则 `/service.Class/Method`，共 **69 个方法 / 17 个服务**。
- 服务端面：`BoundaryMetaServer-main/index.js`（48,065 B）共实现 **25 个方法**。
- proto 请求/响应 schema：BoundaryMetaServer-main 自带 47 个 .proto（上游 ProjectRebound 逆向产物）。
- 局限：字符串提取只证明"客户端引用了该 RPC"，不证明调用时机与频率；
  部分 v1/internal 方法可能已废弃或仅服务器内部使用，需抓包确认。

## 矩阵（✅=本地已实现 ❌=缺失）

### account.InternalAccount（2）
| 方法 | 状态 | 推测用途 |
|---|---|---|
| GetAceId | ❌ | 账号→Ace 反作弊 ID 映射 |
| GetUserId | ❌ | 账号→平台账户 ID |

### assets.Assets（9）
| 方法 | 状态 | 备注 |
|---|---|---|
| GetPlayerArchive | ❌ | v1 旧版，可能已废弃 |
| GetPlayerArchiveV2 | ✅ | 全量档案下发 |
| InternalUnlockAll | ❌ | 服务器内部 |
| QueryAssets | ✅ | 48 武器 + 257 配件 |
| QueryAssetsInMatch | ❌ | **局内资产查询**（对局中动态查询） |
| UpdateRoleArchive | ❌ | v1 旧版 |
| UpdateRoleArchiveV2 | ✅ | 干员档案回写 |
| UpdateWeaponArchive | ❌ | v1 旧版 |
| UpdateWeaponArchiveV2 | ✅ | 武器档案回写（改装/经验） |

### challenge.Challenge（2）— 挑战/通行证
| 方法 | 状态 |
|---|---|
| GetChallengeGroupsProgress | ❌ |
| UpdateChallengeGroups | ❌ |

### chat.chat（8）— 聊天频道
| 方法 | 状态 |
|---|---|
| AddMember / Create / Join / Leave / QueryJoined / RemoveMember / SendChatMessage | ❌（7 个） |
| TextFilter | ✅（敏感词过滤） |

### collector.Collector（2）— 遥测（低优先级）
| 方法 | 状态 |
|---|---|
| LogClientEvent / LogGameEvent | ❌ |

### event.Event（1）
| 方法 | 状态 |
|---|---|
| QueryOperatingEvent | ✅ |

### eventtracking.EventTracking（1）
| 方法 | 状态 |
|---|---|
| Record | ✅ |

### feedback.feedback（2）— 反馈/举报
| 方法 | 状态 |
|---|---|
| Create / CreateReport | ❌ |

### gameplay.Gameplay（4）— 对局记录/生涯（重要）
| 方法 | 状态 | 推测用途 |
|---|---|---|
| PlayerJoinMatch | ❌ | 进局登记（专服→逻辑服） |
| QueryLastMatchData | ❌ | 上局结算数据 |
| QueryRecentMatch | ❌ | 最近对局列表 |
| QueryRecentPlayer | ❌ | 最近队友 |

### matchmaking.Matchmaking（5）— 全部已实现
QueryPlayList / QueryUnityMatchmaking / QueryUnityMatchmakingRegion / StartUnityMatchmaking / StopUnityMatchmaking 均 ✅
（注意：这只覆盖 HTTP 面；UDP 9000 的匹配会话协议是另一套，见"非 RPC 面"）

### mission.Mission（8）
| 方法 | 状态 |
|---|---|
| QueryActivitiesInfo / QueryLoginRecord / QueryProgress / QueryUserEvents | ✅ |
| SignIn / RefreshDailyActivity | ❌（每日签到/日常刷新） |
| InternalAddOrModifyMission / InternalModifyLoginActivity | ❌（内部） |

### notification.Notification（1）
QueryNotification ✅

### party.party（12）— 组队
| 方法 | 状态 |
|---|---|
| Create / Get / QueryPresence / Ready / SetPresence | ✅ |
| AcceptInvitation / Join / Kick / Leave / Promote / RejectInvitation / SendInvitation | ❌（7 个：邀请/踢人/离队/转让） |

> BRT 的房间系统没有走这些 RPC，而是自建 party 链路（见其 PARTY.md）。

### playerdata.PlayerDataClient（5）— 数据统计
| 方法 | 状态 | 备注 |
|---|---|---|
| GetDataStatisticsInfo | ✅ | |
| GetDataStatisticsInfoForDGS | ❌ | **专服（DGS=dedicated game server）上报** |
| InternalAdd / InternalBatchAdd / InternalSet | ❌ | 内部 |

### profile.Profile（1）
QueryCurrency ✅（货币查询；无消费 RPC，消费在 store）

### redeem.Redeem（2）— 兑换码
CheckVCFromPSN ❌ / UseRedeemCode ❌

### store.Store（4）— 商城/黑市（完全缺失）
| 方法 | 状态 |
|---|---|
| QueryArmory / PurchaseInArmory | ❌ |
| QueryPersonalBlackMarket / PurchaseInBlackMarket | ❌ |

## 汇总

- 客户端面 69 个：已实现 **25**（36%），缺失 **44**
- 缺失里剔除内部/遥测/旧版后，**可见的功能缺口 ≈ 34 个**：
  商城 4、聊天频道 7、组队管理 7、对局记录/生涯 4、签到日常 2、挑战 2、兑换码 2、
  账号映射 2、反馈举报 2、局内资产查询 1、专服统计上报 1
- 已覆盖最好的：匹配（HTTP 面 5/5）、档案/资产（4/9 核心全在）、任务查询、通知

## 非 RPC 面（同样要复刻）

| 面 | 端口 | 现状 |
|---|---|---|
| 登录门/gate | HTTP（客户端启动时） | meta server 有部分（账号校验读 MatchServer SQLite） |
| 匹配 UDP 发现 | 9000 | discovery payload 明文 JSON ✅；**会话状态机（票据握手/心跳/分配）未逆向** |
| 专服启动 | `-match=<ip>` + ProjectReboundServerLauncher | BRT 已验证 ✅（零售 exe 当专服） |
| 专服→逻辑服上报 | playerdata/gameplay 的 ForDGS/Internal 方法 | ❌ |

## 复刻路线（不依赖本地形态）

- **P0（本文档）** RPC 全量盘点 ✅
- **P1 中心逻辑服可部署化**：把 meta server 整理成可上 VPS 的服务（账号/档案/资产/任务/通知/货币），
  客户端 `-LogicServerURL=<公网>` 直连；数据从 SQLite 迁到正经存储
- **P2 房间登记与发现**：专服开机→向中心服注册（地图/模式/端口/人数）→匹配结果下发地址；
  逆向 UDP 9000 会话协议打通客户端进房
- **P3 功能补齐**（按可见度排序）：组队管理 7 → 对局记录/生涯 4 → 商城读 2（Query*）→
  签到 2 → 挑战 2 → 商城购买 2 + 兑换码 2 → 聊天频道 7 → 反馈 2
- **P4 闭环**：PlayerJoinMatch + GetDataStatisticsInfoForDGS，专服结算回写生涯

## 已知相关 bug（记录）

- 新增武器（NOVA-01/02、废案 RU-KP9/RU-PTRD/RU-TP82）**不能改装配件**（实测，2026-12-15）。
  初步怀疑：配件兼容表按武器 ID 或 ini 列表索引匹配，新增武器没有对应条目
  （`DT_WeaponPartDefinition` / `DT_WeaponPartRedirection` / `DT_WeaponSuitDefinition`）。
  已在 docs/side-lines/nova-01/weapon-add-progress.md 二十三节记录，暂缓。
