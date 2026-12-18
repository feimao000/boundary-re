# 第三方工具 / 库

本仓库**不包含**第三方二进制，只记录本项目用到的工具与获取方式。请按各自许可证使用。

**放置约定**（见 `REPRODUCE.md`「路径约定」）：下载后的工具放到仓库根下的 `thirdparty/`（已 .gitignore）——
`thirdparty/ghidra_12.2_PUBLIC/`、`thirdparty/jdk-25.0.5.1+2/`、`thirdparty/repak/`（`ghidra/*.bat` 里的名字可按实际版本改）。
UE 4.27 装在 `UE427_ROOT`（默认 `%ProgramFiles%\Epic Games\UE_4.27`），游戏在 `BOUNDARY_GAME_DIR`（默认 `..\boundary-game`）。

| 工具 | 用途 | 获取 | 许可 |
|---|---|---|---|
| Unreal Engine 4.27.2 | 编辑器/编译/cook | Epic Games Launcher | Epic EULA（需自行安装） |
| Ghidra 12.2 | 反编译 native 函数（`ghidra/` 脚本） | github.com/NationalSecurityAgency/ghidra | Apache-2.0 |
| Dumper-7 | 从游戏生成 SDK（`gen_ue_types.py` 的输入） | github.com/Encryqed/Dumper-7 | 见其仓库 |
| repak | 打包 V11 pak | github.com/trumank/repak | 见其仓库 |
| Python 3.12 + capstone / pefile / lief / keystone / pycryptodome / numpy | 解析、反汇编、补丁、AES | pypi | 各自许可证 |
| Node.js | 本地 meta 服务器（`metaserver/`） | nodejs.org | MIT |
| JDK | 运行 Ghidra 脚本 | Adoptium 等 | GPL+CE |
| x64dbg / Cheat Engine 等 | 调试（可选） | 各自站点 | 见各自许可 |

说明：`metaserver/` 改写自上游 ProjectRebound 的本地 meta 服务器实现（AGPL-3.0），
详见 `metaserver/LICENSE.txt`；上游仓库地址请参考 `docs/side-lines/early-stages/stage-f-metaserver.md`。
