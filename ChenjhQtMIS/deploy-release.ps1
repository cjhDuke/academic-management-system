param(
    [switch]$Sign
)

$ErrorActionPreference = 'Stop'

$projectDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$qtBin = 'D:\Qt\6.8.3\mingw_64\bin'
$mingwBin = 'D:\Qt\Tools\mingw1310_64\bin'
$pgBin = 'C:\Program Files\psqlODBC\1600\bin'
$releaseExe = Join-Path $projectDir 'release\ChenjhQtMIS.exe'
$distDir = Join-Path $projectDir 'dist\ChenjhQtMIS'
$distExe = Join-Path $distDir 'ChenjhQtMIS.exe'

if (-not (Test-Path $releaseExe)) {
    throw "Release exe not found: $releaseExe"
}

New-Item -ItemType Directory -Path $distDir -Force | Out-Null
Copy-Item -LiteralPath $releaseExe -Destination $distExe -Force

$env:PATH = "$mingwBin;$qtBin;$pgBin;$env:PATH"
& (Join-Path $qtBin 'windeployqt.exe') --release --compiler-runtime --force $distExe

foreach ($dll in @('libpq.dll', 'libssl-3-x64.dll', 'libcrypto-3-x64.dll', 'msvcp140.dll', 'vcruntime140.dll')) {
    $source = Join-Path $pgBin $dll
    if (Test-Path $source) {
        Copy-Item -LiteralPath $source -Destination $distDir -Force
    }
}

$signScript = Join-Path $projectDir 'sign-local.ps1'
if ($Sign -and (Test-Path $signScript)) {
    & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $signScript
} elseif (-not $Sign) {
    Write-Host "Leaving exe unsigned because Windows Application Control may block local self-signed builds."
}

Write-Host "Deployed to $distDir"
