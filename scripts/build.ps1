# Builds the trainer and the game-folder loader into dist\, then packs the two ZIPs in release\.
# -PackOnly packs what is already in dist\.
# Needs Visual Studio 2022 (or its Build Tools) with the C++ workload.
#Requires -Version 7
param([switch]$PackOnly)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$sdk = "$root\third_party\vicehook"
if (-not $PackOnly) {
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vs) { throw 'Visual Studio C++ tools not found' }
New-Item -ItemType Directory -Force "$root\build", "$root\dist", "$root\release" | Out-Null

# Import libraries for the system functions the loader uses, under the names the game imports them by
$apis = [ordered]@{
    'libraryloader-l1-2-0'  = 'GetModuleFileNameW', 'GetModuleHandleW', 'GetProcAddress', 'LoadLibraryExW'
    'processthreads-l1-1-0' = @('CreateThread')
    'handle-l1-1-0'         = @('CloseHandle')
}
$makeLibs = foreach ($api in $apis.Keys) {
    Set-Content "$root\build\$api.def" (@("LIBRARY api-ms-win-core-$api.dll", 'EXPORTS') + $apis[$api]) -Encoding ascii
    "lib /nologo /machine:x64 /def:`"$root\build\$api.def`" /out:`"$root\build\$api.lib`" >nul || exit /b 1"
}
$apiLibs = ($apis.Keys | ForEach-Object { "`"$root\build\$_.lib`"" }) -join ' '

Set-Content "$root\build\build.cmd" -Encoding ascii @"
@echo off
call "$vs\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cl /nologo /std:c++17 /O2 /MT /EHsc /W4 /WX /utf-8 /LD /DNOMINMAX /DWIN32_LEAN_AND_MEAN ^
  /I"$sdk\inc" /I"$sdk\data" "$root\src\neontrainer.cpp" /Fo"$root\build\\" ^
  /link "$sdk\lib\ViceHook.lib" user32.lib /OUT:"$root\dist\NeonTrainer.asi" /IMPLIB:"$root\build\NeonTrainer.lib" || exit /b 1
$($makeLibs -join "`r`n")
cl /nologo /std:c++17 /O1 /GS- /W4 /WX /utf-8 /LD /DWIN32_LEAN_AND_MEAN "$root\src\gamefolder.cpp" /Fo"$root\build\\" ^
  /link /NODEFAULTLIB /ENTRY:DllMain $apiLibs /OUT:"$root\dist\amd_fidelityfx_loader_xbox.dll" /IMPLIB:"$root\build\gamefolder.lib"
"@
& cmd /c "`"$root\build\build.cmd`""
if ($LASTEXITCODE) { throw "Build failed ($LASTEXITCODE)" }
}

# Only the ViceHook.dll of its author's 0.34.0 release goes into the ZIPs
if ((Get-FileHash "$sdk\bin\ViceHook.dll" -Algorithm SHA256).Hash -ne 'F5EB35AA9129BCFC2D0F89075ED2A00321270AEC248FCB8D2FEF77F749B9CBD8') { throw 'ViceHook.dll is not the expected file' }

# NeonTrainer-VODKA.zip: the mods folder. NeonTrainer-GameFolder.zip: the same plus the loader DLL.
New-Item -ItemType Directory -Force "$root\release" | Out-Null
foreach ($kind in 'VODKA', 'GameFolder') {
    $pkg = "$root\build\package-$kind"
    if (Test-Path $pkg) { Remove-Item $pkg -Recurse -Force }
    New-Item -ItemType Directory -Force "$pkg\mods", "$pkg\licenses" | Out-Null
    Copy-Item "$sdk\bin\ViceHook.dll", "$root\dist\NeonTrainer.asi", "$root\scripts\NeonTrainer.ini" "$pkg\mods"
    if ($kind -eq 'GameFolder') { Copy-Item "$root\dist\amd_fidelityfx_loader_xbox.dll" $pkg }
    Copy-Item "$sdk\LICENSE" "$pkg\licenses\LICENSE-ViceHook.txt"
    Copy-Item "$sdk\LICENSE-nativedb" "$pkg\licenses\LICENSE-nativedb.txt"
    Copy-Item "$root\third_party\kerosene\LICENSE" "$pkg\licenses\LICENSE-Kerosene.txt"
    Copy-Item "$sdk\NOTICE.md" "$pkg\licenses\NOTICE-ViceHook.md"
    Copy-Item "$root\scripts\README-$kind.txt" "$pkg\README.txt"
    Compress-Archive "$pkg\*" "$root\release\NeonTrainer-$kind.zip" -Force
}
Get-ChildItem "$root\dist\*", "$root\release\*.zip" | Format-Table Name, Length
