# Windows 构建脚本：生成 MSI 安装包并复制到 build/app/windows。
$ErrorActionPreference = 'Stop'

Write-Host '开始构建 pyDrone Controller（Windows）...'

npm install
if ($LASTEXITCODE -ne 0) { throw 'npm install 失败' }

npm run tauri:build -- --bundles msi
if ($LASTEXITCODE -ne 0) { throw 'Tauri Windows 构建失败' }

$outputDir = Join-Path $PSScriptRoot '../../build/app/windows'
New-Item -ItemType Directory -Force -Path $outputDir | Out-Null

$bundleDir = Join-Path $PSScriptRoot '../src-tauri/target/release/bundle'
Get-ChildItem -Path $bundleDir -Recurse -Include *.msi,*.exe | ForEach-Object {
    Copy-Item -Path $_.FullName -Destination $outputDir -Force
}

Write-Host "Windows 产物已复制到 $outputDir"
