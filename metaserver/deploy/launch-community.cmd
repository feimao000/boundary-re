@echo off
rem 边境社区版 · 客户端启动器：连接指定的中心逻辑服
rem 用法：把本文件发给玩家，改好 LOGIC_URL 后双击即可
setlocal
rem ── 中心逻辑服地址（改成部署服务器的公网地址）──
set "LOGIC_URL=http://127.0.0.1:8000"
rem ── 本机游戏目录（按需修改）──
set "GAME_DIR=C:\Games\Boundary"

start "" "%GAME_DIR%\ProjectBoundary\Binaries\Win64\ProjectBoundarySteam-Win64-Shipping.exe" -LogicServerURL=%LOGIC_URL%
