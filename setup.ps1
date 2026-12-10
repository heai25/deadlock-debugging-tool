# Rac4 Workbench prerequisite setup.
# Run this once you have an internet connection:
#   powershell -ExecutionPolicy Bypass -File setup.ps1
#
# It clones the SN toolchain mirrors + m2c + asm-differ, then builds the venv and
# installs the pinned disassembler packages. The game disc ISO is NOT here — you
# must dump it yourself (see the note at the end).
#
# Options:
#   -PythonExe <path>   python to build the venv with (default: auto-detect 3.12/3.11/3.10)
param([string]$PythonExe = "")
$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot

function Need($cond, $msg) { if (-not $cond) { throw $msg } }

# --- 1. clone the public repos (skip any that already exist) -----------------
$clones = @(
    @{ url = "https://github.com/AngheloAlf/SN-Systems-ProDG_for_PS2_3.01"; dest = "toolchain\sn-prodg-3.01" },
    @{ url = "https://github.com/AngheloAlf/sce_ps2_sdk_24";                dest = "toolchain\sn-prodg-24" },
    @{ url = "https://github.com/matt-kempster/m2c";                        dest = "tools\ext\m2c" },
    @{ url = "https://github.com/simonlindholm/asm-differ";                 dest = "tools\ext\asm-differ" }
)
foreach ($c in $clones) {
    $dest = Join-Path $root $c.dest
    if (Test-Path (Join-Path $dest ".git")) {
        Write-Host "skip  $($c.dest) (already cloned)"
        continue
    }
    Write-Host "clone $($c.url) -> $($c.dest)"
    New-Item -ItemType Directory -Force (Split-Path $dest) | Out-Null
    git clone $c.url $dest
    Need ($LASTEXITCODE -eq 0) "git clone failed for $($c.url)"
}

# --- 2. pick a python (3.12 preferred; the pinned packages predate 3.13+) ----
function Find-Python {
    if ($PythonExe -and (Get-Command $PythonExe -ErrorAction SilentlyContinue)) { return $PythonExe }
    foreach ($cand in @("py -3.12", "py -3.11", "py -3.10", "python3.12", "python3.11", "python3.10")) {
        $parts = $cand.Split(" ")
        try {
            $v = & $parts[0] $(if ($parts.Count -gt 1) { $parts[1] }) --version 2>&1
            if ($v -match "Python (\d+)\.(\d+)") {
                $maj = [int]$Matches[1]; $min = [int]$Matches[2]
                if ($maj -eq 3 -and $min -le 12) { return $cand }
            }
        } catch {}
    }
    return $null
}
$py = Find-Python
Need $py @"
No suitable Python found. Install Python 3.12 (x64) from https://www.python.org/downloads/release/python-31210/
then re-run this script, or pass -PythonExe <path to python 3.12>.
"@
Write-Host "using python: $py"

# --- 3. venv + pinned packages ----------------------------------------------
$venvPy = Join-Path $root "venv\Scripts\python.exe"
if (-not (Test-Path $venvPy)) {
    Write-Host "creating venv\ ..."
    & $py -m venv venv
    Need ($LASTEXITCODE -eq 0) "venv creation failed"
}
Write-Host "installing requirements.txt into venv\ (this can take a few minutes) ..."
& $venvPy -m pip install --upgrade pip
& $venvPy -m pip install -r (Join-Path $root "requirements.txt")
Need ($LASTEXITCODE -eq 0) "pip install failed"

Write-Host ""
Write-Host "Done. venv is ready at venv\Scripts\python.exe."
Write-Host ""
Write-Host "STILL NEEDED (cannot be automated):"
Write-Host "  1. Dump your Ratchet: Deadlocked disc to baserom\SCUS_974.65.iso"
Write-Host "     (expected SHA-1 aa91b1c3b9b1a244320c47580b77342ef9856e95)."
Write-Host "  2. Unpack the overlays with the wrench build (chaoticgd/wrench)."
Write-Host "  3. Then run, from the repo root:"
Write-Host "       venv\Scripts\python.exe tools\levels.py dump"
Write-Host "       bash tools\setup_asm.sh"
Write-Host "       venv\Scripts\python.exe tools\progress.py --write"
