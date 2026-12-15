@echo off
rem 边境社区版 · 中心逻辑服（Windows 形态）
rem 纯逻辑服：只填 BOUNDARY_PUBLIC_HOST
rem 本机托管 DS/客户端：再填 BOUNDARY_GAME_DIR（游戏目录，内含 ProjectBoundary\）

setlocal
cd /d "%~dp0.."

rem ── 按需修改 ─────────────────────────────────────────────
set "BOUNDARY_PUBLIC_HOST=127.0.0.1"
rem set "BOUNDARY_GAME_DIR=C:\Games\Boundary"
rem set "PR_MATCHSERVER_DB=C:\Games\Boundary\matchserver-win-x64\projectrebound-matchserver.db"
rem ────────────────────────────────────────────────────────

where node >nul 2>nul
if errorlevel 1 (
  echo [!] PATH 里没有 node.exe，请安装 Node.js 22+ 或把本脚本里的 node 换成完整路径
  pause
  exit /b 1
)
node index.js
pause
