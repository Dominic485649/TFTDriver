param(
    [string]$FontName = "demo_ascii_8x16",
    [string]$PictureName = "demo_picture_56"
)

# 生成一份默认字体与图片资源到根 generated 目录。
$repoRoot = Split-Path $PSScriptRoot -Parent
python "$repoRoot\fonttool.py" --preset ascii_8x16 --name $FontName
python "$repoRoot\pictool.py" --preset rgb565_240x320 --input "$repoRoot\picture\samples\picture_56.bmp" --name $PictureName
