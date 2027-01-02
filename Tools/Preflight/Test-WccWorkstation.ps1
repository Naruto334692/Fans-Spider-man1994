# WCC local environment preflight
# Read-only check for the Godot 4.8 + T3 Code workstation.
# Compatible with Windows PowerShell 5.1+; does not install, modify, authenticate, or push anything.

$ErrorActionPreference = "Continue"
$failed = $false

function Write-Check {
    param([string]$Name, [bool]$Ok, [string]$Detail)
    $state = if ($Ok) { "OK" } else { "MISSING/FAIL" }
    Write-Host ("[{0}] {1}: {2}" -f $state, $Name, $Detail)
    if (-not $Ok) { $script:failed = $true }
}

function Test-Command {
    param([string]$Name, [string[]]$VersionArgs = @("--version"))
    $command = Get-Command $Name -ErrorAction SilentlyContinue
    if (-not $command) {
        Write-Check $Name $false "not found in PATH"
        return
    }

    $detail = $command.Source
    try {
        $output = & $Name @VersionArgs 2>&1 | Select-Object -First 1
        if ($output) { $detail = [string]$output }
    } catch {
        $detail = "found; version command failed: $($_.Exception.Message)"
    }
    Write-Check $Name $true $detail
}

Write-Host "WEB CITY CHRONICLES - workstation preflight"
Write-Host "Read-only. No files, settings, credentials, or Git refs will be changed."
Write-Host ""

Test-Command "git" @("--version")
Test-Command "godot" @("--version")
Test-Command "godot4" @("--version")
Test-Command "t3" @("--version")
Test-Command "codex" @("--version")
Test-Command "gh" @("--version")

$repoRoot = $null
try {
    $repoRoot = (& git rev-parse --show-toplevel 2>$null)
} catch {
    $repoRoot = $null
}

if ($repoRoot) {
    Write-Check "Git repository" $true $repoRoot.Trim()
    $branchName = (& git -C $repoRoot branch --show-current 2>$null)
    Write-Check "Current branch" ($LASTEXITCODE -eq 0 -and $branchName) ([string]$branchName).Trim()

    $projectFile = Join-Path $repoRoot "project.godot"
    Write-Check "Godot project file" (Test-Path $projectFile) $projectFile

    $origin = (& git -C $repoRoot remote get-url origin 2>$null)
    if ($LASTEXITCODE -eq 0 -and $origin) {
        # Report only the host; never print a URL that might contain embedded credentials.
        $hostName = "configured"
        if ($origin -match "^(?:https?://)?([^/:@]+)") { $hostName = $Matches[1] }
        elseif ($origin -match "^git@([^:]+):") { $hostName = $Matches[1] }
        Write-Check "Git origin" $true $hostName
    } else {
        Write-Check "Git origin" $false "origin remote is not configured"
    }

    $status = @(& git -C $repoRoot status --porcelain 2>$null)
    Write-Check "Git status" ($LASTEXITCODE -eq 0) ("{0} changed/untracked path(s)" -f $status.Count)
} else {
    Write-Check "Git repository" $false "run this script from inside the project checkout"
}

Write-Host ""
if ($failed) {
    Write-Host "RESULT: ACTION REQUIRED - review missing tools or repository checks above."
    exit 1
}
Write-Host "RESULT: BASIC PREFLIGHT PASSED. This does not prove Godot import/build or T3/GitHub authentication."
exit 0
