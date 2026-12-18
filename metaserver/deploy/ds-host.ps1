# 边境社区版 · DS 宿主代理（在 Windows + 有游戏文件的机器上运行）
# 作用：无头拉起零售 exe 当对局服务器(DS)，并向中心逻辑服注册/心跳。
#
# 用法（管理员不需要；防火墙放行 7777/udp）：
#   powershell -ExecutionPolicy Bypass -File ds-host.ps1 `
#     -LogicUrl "http://你的逻辑服:8000" `
#     -GameDir  "..\boundary-game" `   （游戏根目录；见 REPRODUCE.md「路径约定」）
#     -PublicIp "本机的公网或局域网IP" `
#     -Map "warehouse" -Port 7777
param(
    [Parameter(Mandatory=$true)][string]$LogicUrl,
    [Parameter(Mandatory=$true)][string]$GameDir,
    [Parameter(Mandatory=$true)][string]$PublicIp,
    [string]$Map = "warehouse",
    [string]$Mode = "BP_PBGameMode_Rush_PVE_Normal",
    [int]$Port = 7777,
    [int]$Capacity = 8,
    [string]$DsId = ("ds-" + $env:COMPUTERNAME + "-" + $Port)
)
$ErrorActionPreference = "Stop"

$exe = Join-Path $GameDir "ProjectBoundary\Binaries\Win64\ProjectBoundarySteam-Win64-Shipping.exe"
if (-not (Test-Path $exe)) { Write-Error "找不到游戏 exe: $exe"; exit 1 }
$win64 = Split-Path $exe

# 1) 注册进中心 DS 池
$body = @{ id = $DsId; host = $PublicIp; port = $Port; players = 0; capacity = $Capacity } | ConvertTo-Json
$r = Invoke-RestMethod -Uri "$LogicUrl/api/ds/register" -Method Post -Body $body -ContentType "application/json" -TimeoutSec 10
Write-Host "[ds-agent] registered: $($r.id) (pool size $($r.size))"

# 2) 心跳循环 + 掉线自动重启 DS
while ($true) {
    try {
        $proc = Get-Process -Name "ProjectBoundarySteam-Win64-Shipping" -ErrorAction SilentlyContinue |
            Where-Object { $_.Path -eq $exe } | Select-Object -First 1
        if (-not $proc) {
            Write-Host "[ds-agent] launching DS: $Map/$Mode on port $Port"
            $dsArgs = @(
                "-log", "-server", "-nullrhi",
                "-map=$Map", "-mode=/Game/Online/GameMode/$Mode.${Mode}_C",
                "-port=$Port", "-external=$Port", "-pve",
                "-servername=$DsId", "-serverregion=CN",
                "-online=$LogicUrl", "-serverdebuglog"
            )
            Start-Process -FilePath $exe -ArgumentList $dsArgs -WorkingDirectory $win64 -WindowStyle Hidden
            Start-Sleep -Seconds 20
        }
        # 玩家数 DS 不上报就先报 0（占位；P4 接 GetDataStatisticsInfoForDGS 后改真实值）
        $hb = @{ id = $DsId; players = 0 } | ConvertTo-Json
        Invoke-RestMethod -Uri "$LogicUrl/api/ds/heartbeat" -Method Post -Body $hb -ContentType "application/json" -TimeoutSec 10 | Out-Null
    } catch {
        Write-Host "[ds-agent] heartbeat failed: $($_.Exception.Message)"
    }
    Start-Sleep -Seconds 25
}
