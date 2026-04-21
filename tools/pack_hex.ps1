param(
    [Parameter(Mandatory = $true)][string]$InputIhx,
    [string]$OutputHex
)

# 使用 packihx 把 IHX 打包成 HEX。
$inputPath = Resolve-Path $InputIhx
if (-not $OutputHex) {
    $OutputHex = [System.IO.Path]::ChangeExtension($inputPath, ".hex")
}

$packihx = Get-Command packihx -ErrorAction SilentlyContinue
if (-not $packihx) {
    throw "packihx not found in PATH."
}

& $packihx.Source $inputPath | Set-Content -Path $OutputHex -Encoding ascii
Write-Host "Packed HEX: $OutputHex"
