param(
    [string] $HostName = '192.168.174.128',
    [int] $Port = 26000,
    [string] $Database = 'ChenjhMIS11',
    [string] $UserName = 'cjh_mis11',
    [string] $Password = 'CourseDesign@2026#11'
)

$ErrorActionPreference = 'Stop'
$connectionString = "Driver={PostgreSQL Unicode(x64)};Server=$HostName;Port=$Port;Database=$Database;Uid=$UserName;Pwd=$Password;Timeout=8;"
$connection = [System.Data.Odbc.OdbcConnection]::new($connectionString)
$connection.Open()

try {
    $scriptPath = Join-Path $PSScriptRoot '08_upgrade_v2026.sql'
    $segments = (Get-Content -Raw -Encoding utf8 $scriptPath) -split '(?m)^--@@\s*$'
    foreach ($segment in $segments) {
        $statement = $segment.Trim()
        if (-not $statement) {
            continue
        }
        $command = $connection.CreateCommand()
        $command.CommandTimeout = 120
        $command.CommandText = $statement
        [void] $command.ExecuteNonQuery()
    }
    Write-Host 'Database upgrade completed.'
}
catch {
    try {
        $rollback = $connection.CreateCommand()
        $rollback.CommandText = 'ROLLBACK'
        [void] $rollback.ExecuteNonQuery()
    }
    catch {
    }
    throw
}
finally {
    $connection.Close()
}
