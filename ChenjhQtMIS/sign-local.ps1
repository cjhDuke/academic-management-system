$ErrorActionPreference = 'Stop'

$projectDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$exe = Join-Path $projectDir 'dist\ChenjhQtMIS\ChenjhQtMIS.exe'
$subject = 'CN=ChenjhMIS11 Course Design Local Code Signing'

if (-not (Test-Path $exe)) {
    throw "Release exe not found: $exe. Run deploy-release.ps1 first."
}

$cert = Get-ChildItem Cert:\CurrentUser\My -CodeSigningCert |
    Where-Object { $_.Subject -eq $subject } |
    Select-Object -First 1

if (-not $cert) {
    $cert = New-SelfSignedCertificate `
        -Subject $subject `
        -Type CodeSigningCert `
        -CertStoreLocation Cert:\CurrentUser\My `
        -KeyUsage DigitalSignature `
        -KeyAlgorithm RSA `
        -KeyLength 2048 `
        -HashAlgorithm SHA256 `
        -NotAfter (Get-Date).AddYears(3)
}

$certPath = Join-Path $env:TEMP 'ChenjhMIS11-CodeSigning.cer'
Export-Certificate -Cert $cert -FilePath $certPath -Force | Out-Null
Import-Certificate -FilePath $certPath -CertStoreLocation Cert:\CurrentUser\TrustedPublisher | Out-Null
Import-Certificate -FilePath $certPath -CertStoreLocation Cert:\CurrentUser\Root | Out-Null

$signature = Set-AuthenticodeSignature -FilePath $exe -Certificate $cert -HashAlgorithm SHA256
if ($signature.Status -ne 'Valid') {
    throw "Signing failed: $($signature.Status) $($signature.StatusMessage)"
}

Write-Host "Signed: $exe"
Write-Host "Certificate: $($cert.Thumbprint)"
