param([switch]$Uninstall, [string]$Game, [ValidateSet('Ask', 'Extend', 'Original')][string]$Levels = 'Ask')
# Ultrawide (21:9) mod for Super Meat Boy (Steam 1.2.5).
# Never changes the game files or the saves: it only adds dinput8.dll and smbwide.ini next to the game.
$ErrorActionPreference = 'Stop'
$ExpectedExe = 'E5C6CCF86AE3424D130727567F53DF2863F63D8F0736011C9A3AC96B722D6699'
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$record = Join-Path $here 'installed.txt'
$bak = Join-Path $here 'backup\SuperMeatBoy.exe.bak'
function Get-Sha($f) { (Get-FileHash -Algorithm SHA256 -LiteralPath $f).Hash }
function Stop-With($m) { Write-Host ''; Write-Host "STOPPED: $m" -ForegroundColor Yellow; exit 1 }
function Get-Setting($f, $name, $default) {
    if (Test-Path -LiteralPath $f) { foreach ($l in Get-Content -LiteralPath $f) { if ($l -match "^\s*$name\s*=\s*(\d+)") { return [int]$Matches[1] } } }
    return $default
}

if (-not $Game) { $Game = Split-Path -Parent $here }
$exe = Join-Path $Game 'SuperMeatBoy.exe'
$dll = Join-Path $Game 'dinput8.dll'
$ini = Join-Path $Game 'smbwide.ini'
if (-not (Test-Path -LiteralPath $exe)) { Stop-With "SuperMeatBoy.exe was not found in '$Game'. Put the mod folder INSIDE the game folder." }
$running = Get-Process SuperMeatBoy -ErrorAction SilentlyContinue | Where-Object { $_.Path -eq $exe }
if ($running) { Stop-With 'Super Meat Boy is running. Close it and try again.' }
$source = Join-Path $here 'dinput8.dll'
$template = Join-Path $here 'smbwide.ini'

if ($Uninstall) {
    if (Test-Path -LiteralPath $dll) {
        $known = @(); if (Test-Path -LiteralPath $record) { $known += @(Get-Content -LiteralPath $record)[0] }
        if (Test-Path -LiteralPath $source) { $known += Get-Sha $source }
        if ($known -notcontains (Get-Sha $dll)) { Stop-With 'the dinput8.dll in the game folder does not belong to this mod. It was left alone.' }
        Remove-Item -LiteralPath $dll
        Write-Host 'dinput8.dll removed.'
    } else { Write-Host 'The mod is not installed.' }
    if (Test-Path -LiteralPath $ini) { Remove-Item -LiteralPath $ini; Write-Host 'smbwide.ini removed.' }
    if (Test-Path -LiteralPath $record) { Remove-Item -LiteralPath $record }
    if ((Get-Sha $exe) -eq $ExpectedExe) { Write-Host 'SuperMeatBoy.exe is intact (identical to the original).' -ForegroundColor Green }
    else { Write-Host "SuperMeatBoy.exe is no longer the original 1.2.5 version. This mod never changes it, so this is probably a Steam update. Original copy: $bak" -ForegroundColor Yellow }
    Write-Host ''; Write-Host 'Before you play again, go back to a 16:9 resolution: without the mod, levels are black in 21:9.' -ForegroundColor Yellow
    exit 0
}

if (-not (Test-Path -LiteralPath $source) -or -not (Test-Path -LiteralPath $template)) { Stop-With 'dinput8.dll or smbwide.ini is missing from the mod folder.' }
$h = Get-Sha $exe
if ($h -ne $ExpectedExe) { Stop-With "this version of SuperMeatBoy.exe is not supported (SHA-256 $h). Nothing was changed." }
Write-Host 'Game version recognised: Steam 1.2.5.' -ForegroundColor Green
if (Test-Path -LiteralPath $dll) {
    $old = @(Get-Sha $source); if (Test-Path -LiteralPath $record) { $old += @(Get-Content -LiteralPath $record)[0] }
    if ($old -notcontains (Get-Sha $dll)) { Stop-With 'another dinput8.dll is already there (another mod?). It was not overwritten.' }
}

# Level option. Display only: the level files are never touched, whatever the answer.
$extend = Get-Setting $ini 'ExtendTerrain' 1
$bars = Get-Setting $ini 'LevelBars' 0
if ($Levels -eq 'Ask') {
    $default = if ($extend -eq 0) { '2' } else { '1' }
    Write-Host ''
    Write-Host 'Many levels were drawn for 16:9, so their ground stops before the edge of an ultrawide screen.'
    Write-Host '  1 = extend the ground to the screen edges (recommended)'
    Write-Host '  2 = keep the levels exactly as they were made'
    Write-Host 'Only the picture changes: level files, collisions and timers stay the same.'
    do { $a = "$(Read-Host "Your choice, 1 or 2 [Enter = $default]")".Trim(); if ($a -eq '') { $a = $default } } until ($a -eq '1' -or $a -eq '2')
    $Levels = if ($a -eq '1') { 'Extend' } else { 'Original' }
    Write-Host ''
}
if ($Levels -eq 'Extend') { $extend = 1; $bars = 0 } else { $extend = 0 }

New-Item -ItemType Directory -Force -Path (Split-Path -Parent $bak) | Out-Null
if (-not (Test-Path -LiteralPath $bak)) { Copy-Item -LiteralPath $exe -Destination $bak }
if ((Get-Sha $bak) -ne $ExpectedExe) { Stop-With "the backup of the exe is damaged: $bak. Delete it and try again." }
Write-Host "Backup of the exe checked: $bak"
Copy-Item -LiteralPath $source -Destination $dll -Force
if ((Get-Sha $dll) -ne (Get-Sha $source)) { Stop-With 'copying dinput8.dll failed.' }
Set-Content -LiteralPath $record -Value (Get-Sha $dll) -Encoding ASCII
(Get-Content -LiteralPath $template) -replace '^ExtendTerrain=.*', "ExtendTerrain=$extend" -replace '^LevelBars=.*', "LevelBars=$bars" | Set-Content -LiteralPath $ini -Encoding ASCII
Write-Host 'Mod installed.' -ForegroundColor Green
if ($extend) { Write-Host 'Levels: ground extended to the screen edges.' } else { Write-Host 'Levels: kept as they were made.' }
Write-Host 'To change this later, run Install.bat again or edit smbwide.ini in the game folder.'
Write-Host 'In the game: HELP & OPTIONS > SETTINGS > VIDEO, then choose 3440x1440 or 2560x1080.'
