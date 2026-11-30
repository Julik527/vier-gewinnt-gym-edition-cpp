# Package the independent V9.0 GUI as a verified Windows candidate.
param([string]$BuildDirectory = "build-gui")
$ErrorActionPreference = "Stop"
Set-StrictMode -Version Latest
$root = Split-Path -Parent $PSScriptRoot
$build = Join-Path $root $BuildDirectory
$dist = Join-Path $root "dist"
$archive = Join-Path $dist "Intelligent-Arena-Windows.zip"
$stage = Join-Path $dist ("arena-stage-" + [Guid]::NewGuid().ToString("N"))
$verify = Join-Path $dist ("arena-verify-" + [Guid]::NewGuid().ToString("N"))
$binary = Get-ChildItem -Path $build -Filter "vier-gewinnt-arena.exe" -Recurse -File |
    Where-Object { $_.FullName -notmatch "[\\/]_deps[\\/]" } | Select-Object -First 1
if ($null -eq $binary) { throw "Arena executable missing" }
New-Item -ItemType Directory -Force -Path $stage | Out-Null
try {
    Copy-Item -LiteralPath $binary.FullName -Destination $stage
    Get-ChildItem -LiteralPath $binary.DirectoryName -Filter "*.dll" -File |
        ForEach-Object { Copy-Item -LiteralPath $_.FullName -Destination $stage }
    Copy-Item -LiteralPath (Join-Path $root "docs/V90_INTELLIGENT_ARENA.md") -Destination (Join-Path $stage "ANLEITUNG.md")
    $sha = (& git -C $root rev-parse HEAD).Trim().ToLowerInvariant()
    if ($LASTEXITCODE -ne 0 -or $sha -notmatch '^[0-9a-f]{40}$') { throw "Missing source revision" }
    Set-Content -LiteralPath (Join-Path $stage "VERSION.txt") -Value $sha -Encoding ascii
    Push-Location $stage
    try {
        & (Join-Path $stage "vier-gewinnt-arena.exe") --self-test
        if ($LASTEXITCODE -ne 0) { throw "Packaged Arena self-test failed" }
    } finally { Pop-Location }
    $expected = @(Get-ChildItem -LiteralPath $stage -File | Sort-Object Name)
    Compress-Archive -Path (Join-Path $stage "*") -DestinationPath $archive -Force
    Expand-Archive -LiteralPath $archive -DestinationPath $verify
    $actual = @(Get-ChildItem -LiteralPath $verify -Recurse -File | Sort-Object Name)
    if ($expected.Count -ne $actual.Count) { throw "ZIP contents differ" }
    foreach ($file in $expected) {
        $copy = Join-Path $verify $file.Name
        if (-not (Test-Path -LiteralPath $copy -PathType Leaf)) { throw "Missing entry: $($file.Name)" }
        if ((Get-FileHash -LiteralPath $file.FullName).Hash -ne (Get-FileHash -LiteralPath $copy).Hash) {
            throw "ZIP checksum mismatch: $($file.Name)"
        }
    }
    $hash = (Get-FileHash -LiteralPath $archive -Algorithm SHA256).Hash.ToLowerInvariant()
    "$hash  Intelligent-Arena-Windows.zip" |
        Set-Content -LiteralPath (Join-Path $dist "SHA256SUMS_ARENA.txt") -Encoding ascii
    Write-Host "Arena candidate ZIP verified: $hash"
} finally {
    # Only unique temporary folders created by this invocation.
    if (Test-Path -LiteralPath $stage) { Remove-Item -LiteralPath $stage -Recurse -Force }
    if (Test-Path -LiteralPath $verify) { Remove-Item -LiteralPath $verify -Recurse -Force }
}
