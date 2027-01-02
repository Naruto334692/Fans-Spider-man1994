[CmdletBinding()]
param(
    [switch]$Force
)

$ErrorActionPreference = "Stop"

$AddonRepository = "https://github.com/YarnSpinnerTool/YarnSpinner-Godot-GDScript.git"
$YarnRepository = "https://github.com/YarnSpinnerTool/YarnSpinner.git"
$AddonCommit = "a89f451983ba4087432a3ac30548c0704c31997a"
$YarnCommit = "be40c83ca03812590194fde354d216a44311c0c9"
$ProjectRoot = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path
$TempRoot = Join-Path ([System.IO.Path]::GetTempPath()) ("wcc-yarn-spinner-" + [guid]::NewGuid().ToString("N"))
$AddonCheckout = Join-Path $TempRoot "YarnSpinner-Godot-GDScript"
$YarnCheckout = Join-Path $TempRoot "YarnSpinner"
$AddonSource = Join-Path $AddonCheckout "addons/yarn_spinner"
$AddonTarget = Join-Path $ProjectRoot "addons/yarn_spinner"
$LicenseSource = Join-Path $AddonCheckout "LICENSE.md"
$LicenseTargetDir = Join-Path $ProjectRoot "licenses"
$LicenseTarget = Join-Path $LicenseTargetDir "YarnSpinner-Godot-GDScript-LICENSE.md"
$NativeCompiler = Join-Path $AddonSource "native/bin/ysc-native-windows-x64.exe"

function Invoke-Git {
    param([string[]]$Arguments)
    & git @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "git command failed (exit $LASTEXITCODE): git $($Arguments -join ' ')"
    }
}

try {
    if (-not (Get-Command git -ErrorAction SilentlyContinue)) {
        throw "Git is required. Install Git for Windows and reopen PowerShell."
    }
    if (-not (Get-Command dotnet -ErrorAction SilentlyContinue)) {
        throw ".NET 10 SDK is required to build the Yarn native compiler. Install .NET 10 SDK and retry."
    }
    $dotnetVersion = (& dotnet --version).Trim()
    if ($LASTEXITCODE -ne 0 -or [int]($dotnetVersion.Split('.')[0]) -lt 10) {
        throw ".NET 10 SDK or newer is required. Detected: $dotnetVersion"
    }
    if (-not (Get-Command bash -ErrorAction SilentlyContinue)) {
        throw "Git Bash is required to run the upstream native compiler build script. Reinstall Git for Windows with Git Bash."
    }
    if ((Test-Path $AddonTarget) -and -not $Force) {
        throw "The add-on already exists at $AddonTarget. Use -Force only when you intend to replace it."
    }

    New-Item -ItemType Directory -Path $TempRoot -Force | Out-Null
    Invoke-Git @("clone", "--filter=blob:none", $YarnRepository, $YarnCheckout)
    Invoke-Git @("-C", $YarnCheckout, "checkout", "--detach", $YarnCommit)

    Invoke-Git @("clone", "--filter=blob:none", "--no-checkout", $AddonRepository, $AddonCheckout)
    Invoke-Git @("-C", $AddonCheckout, "sparse-checkout", "init", "--no-cone")
    Invoke-Git @("-C", $AddonCheckout, "sparse-checkout", "set", "/addons/yarn_spinner/", "/native/", "/LICENSE.md")
    Invoke-Git @("-C", $AddonCheckout, "checkout", "--detach", $AddonCommit)

    if (-not (Test-Path (Join-Path $AddonCheckout "native/build.sh"))) {
        throw "Pinned upstream revision does not contain native/build.sh."
    }
    if (-not (Test-Path $LicenseSource)) {
        throw "Pinned upstream revision does not contain LICENSE.md."
    }

    Push-Location (Join-Path $AddonCheckout "native")
    try {
        & bash ./build.sh windows
        if ($LASTEXITCODE -ne 0) {
            throw "Yarn NativeAOT compiler build failed (exit $LASTEXITCODE). Verify Visual Studio 2022 Build Tools with the Desktop development with C++ workload and Windows SDK are installed."
        }
    }
    finally {
        Pop-Location
    }

    if (-not (Test-Path $NativeCompiler)) {
        throw "Native compiler build completed without producing ysc-native-windows-x64.exe."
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

    Write-Host "Yarn Spinner for Godot installed with its native Windows compiler."
    Write-Host "Yarn Spinner Godot commit: $AddonCommit"
    Write-Host "Yarn compiler source commit: $YarnCommit"
    Write-Host "Add-on: $AddonTarget"
    Write-Host "Licence: $LicenseTarget"
    Write-Host "Enable Yarn Spinner in Project > Project Settings > Plugins."
    Write-Host "Keep the YSPL licence and required Yarn Spinner end-user attribution with the game."
}
finally {
    if (Test-Path $TempRoot) {
        Remove-Item -LiteralPath $TempRoot -Recurse -Force
    }
}
