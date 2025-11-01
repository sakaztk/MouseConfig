$gitSHA = git rev-parse --short HEAD
$rcTemplate = "$PSScriptRoot\MouseConfig.rc.in"
$rcOutputDir = "$PSScriptRoot\Intermediate"
if (!(Test-Path $rcOutputDir)) { New-Item -ItemType Directory -Path $rcOutputDir | Out-Null }
$rcOutput = Join-Path $rcOutputDir "MouseConfig.rc"
$rcContent = Get-Content $rcTemplate -Raw
$rcContent = $rcContent -replace '\$\{GIT_COMMIT\}', $gitSHA
Set-Content -Encoding UTF8 $rcOutput $rcContent
Write-Host "Generated MouseConfig.rc with Git SHA $gitSHA at $rcOutput"