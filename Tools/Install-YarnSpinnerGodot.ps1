[CmdletBinding()]
param(
    [switch]$Force
)

$ErrorActionPreference = "Stop"

$RepositoryUrl = "https://github.com/YarnSpinnerTool/YarnSpinner-Godot-GDScript.git"
$PinnedCommit = "a89f451983ba4087432a3ac30548c0704c31997a"
$ProjectRoot = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path
$TempRoot = Join-Path ([System.IO.Path]::GetTempPath()) ("wcc-yarn-spinner-" + [guid]::NewGuid().ToString("N"))
$AddonSource = Join-Path $TempRoot "addons/yarn_spinner"
$AddonTarget = Join-Path $ProjectRoot "addons/yarn_spinner"
$LicenseSource = Join-Path $TempRoot "LICENSE.md"
$LicenseTargetDir = Join-Path $ProjectRoot "licenses"
$LicenseTarget = Join-Path $LicenseTargetDir "YarnSpinner-Godot-GDScript-LICENSE.md"

function Invoke-Git {
    param([string[]]$Arguments)
    & git @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "git command failed (exit $LASTEXITCODE): git $($Arguments -join ' ')"
    }
}

try {
    if (-not (Get-Command git -ErrorAction SilentlyContinue)) {
        throw "Git is required. Install Git for Windows, reopen PowerShell and retry."
    }

    if ((Test-Path $AddonTarget) -and -not $Force) {
        throw "The add-on already exists at $AddonTarget. Use -Force only when you intend to replace it."
    }

    New-Item -ItemType Directory -Path $TempRoot -Force | Out-Null
    Invoke-Git @("clone", "--filter=blob:none", "--no-checkout", $RepositoryUrl, $TempRoot)
    Invoke-Git @("-C", $TempRoot, "sparse-checkout", "init", "--no-cone")
    Invoke-Git @("-C", $TempRoot, "sparse-checkout", "set", "/addons/yarn_spinner/", "/LICENSE.md")
    Invoke-Git @("-C", $TempRoot, "checkout", "--detach", $PinnedCommit)

    if (-not (Test-Path (Join-Path $AddonSource "plugin.cfg"))) {
        throw "Pinned upstream revision does not contain addons/yarn_spinner/plugin.cfg."
    }
    if (-not (Test-Path $LicenseSource)) {
        throw "Pinned upstream revision does not contain LICENSE.md."
    }

    if (Test-Path $AddonTarget) {
        Remove-Item -LiteralPath $AddonTarget -Recurse -Force
    }
    New-Item -ItemType Directory -Path (Split-Path $AddonTarget -Parent) -Force | Out-Null
    Copy-Item -LiteralPath $AddonSource -Destination $AddonTarget -Recurse
    New-Item -ItemType Directory -Path $LicenseTargetDir -Force | Out-Null
    Copy-Item -LiteralPath $LicenseSource -Destination $LicenseTarget -Force

    if (-not (Test-Path (Join-Path $AddonTarget "plugin.cfg"))) {
        throw "Installation verification failed: plugin.cfg is missing."
    }

    Write-Host "Yarn Spinner for Godot installed."
    Write-Host "Pinned commit: $PinnedCommit"
    Write-Host "Add-on: $AddonTarget"
    Write-Host "Licence: $LicenseTarget"
    Write-Host "Restart the Godot editor and confirm Yarn Spinner is enabled in Project > Project Settings > Plugins."
    Write-Host "Keep Yarn Spinner's attribution and licence with the project. Review the YSPL terms before distributing."
}
finally {
    if (Test-Path $TempRoot) {
        Remove-Item -LiteralPath $TempRoot -Recurse -Force
    }
}
