# ds_keepalive.ps1 -- keep the seeded DS pool entry alive while the online smoke runs.
# The metaserver prunes DS pool entries after 60s (DsPoolTtlMs); the online smoke reaches
# its matchmaking block ~90s after start, so a seeded entry needs a heartbeat.
param(
  [string]$Meta = 'http://127.0.0.1:8000',
  [string]$Id = '',
  [int]$IntervalSec = 8
)
if (-not $Id) { exit 2 }
# Only renew the lease. The mock has no live player count to report.
$body = @{ id = $Id } | ConvertTo-Json -Compress
while ($true) {
  try {
    Invoke-RestMethod -Uri ($Meta + '/api/ds/heartbeat') -Method Post -Body $body -ContentType 'application/json' -TimeoutSec 3 | Out-Null
  } catch { }
  Start-Sleep -Seconds $IntervalSec
}
