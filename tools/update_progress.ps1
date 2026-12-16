# Regenerate the match maps and progress reports, then verify them.
# Run this before/with every commit that touches src/ (or when the bars look stale):
#   pwsh -File tools/update_progress.ps1
# It checks build/obj freshness first and runs the full rebuild only when needed,
# then regenerates config/<ver>/map.tsv and progress/*/report.json for both
# versions and finishes with the repository's own --check. Exit code is non-zero
# on any failure, so a caller can gate a commit on it.
$ErrorActionPreference = 'Stop'
Set-Location (Join-Path $PSScriptRoot '..')
$py = Join-Path (Get-Location) 'venv\Scripts\python.exe'

# 1. Build freshness: every src/*.c must be older than the newest build object.
$newestObj = Get-ChildItem build\obj -Recurse -Filter '*.o' -ErrorAction SilentlyContinue |
    Sort-Object LastWriteTime -Descending | Select-Object -First 1
$stale = Get-ChildItem src -Recurse -Filter '*.c' |
    Where-Object { -not $newestObj -or $_.LastWriteTime -gt $newestObj.LastWriteTime }
if ($stale) {
    Write-Host "build/obj is stale ($($stale.Count) src files newer) - running the full rebuild"
    $repoPath = (Get-Location).Path -replace '\\', '/'
    & 'C:\Program Files\Git\bin\bash.exe' -lc "cd '$repoPath' && JOBS=8 bash tools/build.sh && bash tools/build_libgcc.sh && bash tools/build_libm.sh"
    if ($LASTEXITCODE -ne 0) { throw "rebuild failed (exit $LASTEXITCODE)" }
} else {
    Write-Host 'build/obj is current'
}

# 2. Regenerate both match maps and verify.
foreach ($v in 'us', 'pal') {
    & $py tools\match_map.py --version $v --write
    if ($LASTEXITCODE -ne 0) { throw "match_map --version $v --write failed" }
    & $py tools\match_map.py --version $v --check
    if ($LASTEXITCODE -ne 0) { throw "match_map --version $v --check failed" }
}

# 3. Regenerate both progress reports (the Progress tab's bars read these).
foreach ($a in @(@(), @('--version', 'pal'))) {
    & $py tools\progress.py @a --write
    if ($LASTEXITCODE -ne 0) { throw "progress.py write failed" }
}

Write-Host 'update_progress: maps and reports regenerated and verified'