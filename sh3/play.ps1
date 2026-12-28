# Builds a mod and plays it in the separate test copy of PCSX2 (build/emulator).
# usage: sh3\play.ps1 NAME     plays mods\NAME
#        sh3\play.ps1          plays the exact build
# Closes only that copy of the emulator, because it keeps the disc image open.
param([string]$Name)
$root = Split-Path $PSScriptRoot
$e = Join-Path $root 'build\emulator'
$exe = Join-Path $e 'pcsx2-qt.exe'
$iso = Join-Path $root 'build\disc\game.iso'
Get-Process pcsx2-qt -ErrorAction SilentlyContinue | Where-Object { $_.Path -eq $exe } | ForEach-Object { Stop-Process -Id $_.Id; $_.WaitForExit(10000) | Out-Null }
if ($Name) { node (Join-Path $PSScriptRoot 'mod.cjs') $Name --disc } else { node (Join-Path $PSScriptRoot 'disc.cjs') }
if ($LASTEXITCODE) { exit 1 }
Start-Process $exe -WorkingDirectory $e -ArgumentList '-batch','-fastboot','-logfile',"`"$e\run.log`"",'--',"`"$iso`""
