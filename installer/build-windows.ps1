$ErrorActionPreference = 'Stop'
$Root = Split-Path -Parent $PSScriptRoot
$Build = Join-Path $Root 'build-win'
$Release = Join-Path $Root 'release'
if (Test-Path $Build) { Remove-Item $Build -Recurse -Force }
if (Test-Path $Release) { Remove-Item $Release -Recurse -Force }
New-Item $Release -ItemType Directory | Out-Null
cmake -S $Root -B $Build -DCMAKE_BUILD_TYPE=Release
cmake --build $Build --config Release --parallel
$exe = Join-Path $Build 'Release/MinimalBrowser.exe'
if (!(Test-Path $exe)) { $exe = Join-Path $Build 'MinimalBrowser.exe' }
if (!(Test-Path $exe)) { throw 'MinimalBrowser.exe was not produced' }
Copy-Item $exe $Release
$windeployqt = Get-Command windeployqt.exe -ErrorAction SilentlyContinue
if (!$windeployqt) { throw 'windeployqt.exe is not in PATH. Run this script in a Qt developer environment.' }
windeployqt.exe --release --no-translations --webengine2 $Release\MinimalBrowser.exe
$makensis = Get-Command makensis.exe -ErrorAction SilentlyContinue
if (!$makensis) { throw 'NSIS makensis.exe is not in PATH.' }
Push-Location $Root
& $makensis.Source installer\MinimalBrowser.nsi
Pop-Location
Write-Host "Created: $Root\MinimalBrowser-Setup.exe"
