# Builds tests/core_test.cpp with MSVC and runs it: core_test.ps1 -Root <repo folder> [-TestArgs 'inject 2']
# Run it through gmm_task.ps1 -Script core_test.ps1 for the desktop session (SendInput does nothing in SSH's session 0).
param([string]$Root = (Resolve-Path "$PSScriptRoot\..\..").Path, [string]$Work = 'C:\gmx\gmmanymouse\work', [string]$TestArgs = 'inject 2')
$ErrorActionPreference = 'Continue'
$vc = Get-ChildItem "C:\Program Files*\Microsoft Visual Studio\2022\*\VC\Auxiliary\Build\vcvars64.bat" -ErrorAction SilentlyContinue | Select-Object -First 1
$src = "$Root\source\GMManyMouse_gml\extensions\GMManyMouse\source\src"
New-Item -ItemType Directory -Force "$Work\core" | Out-Null
$cmd = "`"$($vc.FullName)`" >nul && cd /d `"$Work\core`" && cl /nologo /std:c++17 /EHsc /W4 /O2 /DUNICODE /D_UNICODE /I`"$src\core`" `"$Root\tests\core_test.cpp`" `"$src\core\mm_core.cpp`" `"$src\core\mm_keys.cpp`" `"$src\platform\mm_win.cpp`" user32.lib hid.lib cfgmgr32.lib /Fe:core_test.exe"
cmd /c $cmd | Select-String -Pattern 'error|warning' | ForEach-Object { $_.Line }
if (-not (Test-Path "$Work\core\core_test.exe")) { 'BUILD FAILED'; exit 1 }
& "$Work\core\core_test.exe" ($TestArgs -split ' ')
"exit $LASTEXITCODE"
