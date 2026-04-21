param(
    [Parameter(Mandatory = $true)][string]$Port,
    [string]$Protocol = "auto",
    [int]$Baud = 115200,
    [int]$Handshake = 2400,
    [Parameter(Mandatory = $true)][string]$Firmware
)

# 调用根目录 flash.py 包装 stcgal。
$repoRoot = Split-Path $PSScriptRoot -Parent
python "$repoRoot\flash.py" --port $Port --protocol $Protocol --baud $Baud --handshake $Handshake --firmware $Firmware
