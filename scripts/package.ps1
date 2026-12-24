[CmdletBinding()]
param(
    [string]$OutputDir = 'bin/dist'
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$version = & (Join-Path $PSScriptRoot 'version.ps1')
$plugin = Join-Path $root 'bin\DiamondCasino.asi'
if (-not (Test-Path -LiteralPath $plugin)) {
    throw "No build found at $plugin. Build the Release configuration first."
}

$project = Get-Content -Raw -LiteralPath (Join-Path $root 'CMakeLists.txt')
$listing = Get-Content -Raw -LiteralPath (Join-Path $root '.gta6mods\mod.yml')
$gameBuild = [regex]::Match($project, 'CASINO_GAME_BUILD "([^"]+)"').Groups[1].Value
if (-not $gameBuild -or $listing -notmatch "(?m)^game-version: `"$([regex]::Escape($gameBuild))`"\r?$") {
    throw "game-version in .gta6mods/mod.yml has to be $gameBuild, like CASINO_GAME_BUILD in CMakeLists.txt"
}

$output = [System.IO.Path]::GetFullPath([System.IO.Path]::Combine($root, $OutputDir))
$name = "DiamondCasino-$version-windows-x64"
$staging = Join-Path $output $name
$archive = Join-Path $output "$name.zip"
$loosePlugin = Join-Path $output 'DiamondCasino.asi'
$checksums = Join-Path $output 'SHA256SUMS.txt'

foreach ($path in @($staging, $archive, $loosePlugin, $checksums)) {
    if (Test-Path -LiteralPath $path) {
        Remove-Item -LiteralPath $path -Recurse -Force
    }
}
New-Item -ItemType Directory -Path $staging -Force | Out-Null

$bundle = [ordered]@{
    'documentation\installation.md' = 'INSTALL.md'
    'documentation\playing.md'      = 'PLAYING.md'
    'CHANGELOG.md'                  = 'CHANGELOG.md'
    'LICENSE'                       = 'LICENSE.txt'
    'THIRD_PARTY_NOTICES.md'        = 'THIRD_PARTY_NOTICES.md'
}
Copy-Item -LiteralPath $plugin -Destination $staging
foreach ($file in $bundle.GetEnumerator()) {
    Copy-Item -LiteralPath (Join-Path $root $file.Key) -Destination (Join-Path $staging $file.Value)
}

Compress-Archive -Path (Join-Path $staging '*') -DestinationPath $archive
Copy-Item -LiteralPath $plugin -Destination $loosePlugin
Remove-Item -LiteralPath $staging -Recurse -Force

$sums = foreach ($file in @($archive, $loosePlugin)) {
    $hash = (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLowerInvariant()
    "$hash  $(Split-Path -Leaf $file)"
}
[System.IO.File]::WriteAllText($checksums, (($sums -join "`n") + "`n"))

Write-Host "Packaged Diamond Casino $version"
Get-ChildItem -LiteralPath $output -File | ForEach-Object { Write-Host "  $($_.FullName)" }
