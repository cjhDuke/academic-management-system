$ErrorActionPreference = 'Stop'

$projectDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$qtBin = 'D:\Qt\6.8.3\mingw_64\bin'
$postgresClientBin = 'C:\Program Files\psqlODBC\1600\bin'
$exe = Join-Path $projectDir 'release\ChenjhQtMIS.exe'

if (-not (Test-Path $exe)) {
    throw "未找到程序：$exe。请先运行 qmake 和 mingw32-make 构建项目。"
}

$env:PATH = "$qtBin;$postgresClientBin;$env:PATH"
& $exe
