$passed = 0
$failed = 0

function Test-Recovery {
    param(
        [string]$Name,
        [string]$InputData,
        [string]$ExpectedFirst,
        [string]$ExpectedSecond
    )

    $InputData | Set-Content -Encoding ASCII test_input.txt

    $actual = (cmd /c ".\test_scheduling.exe recovery < test_input.txt") -join "`n"
    $exitCode = $LASTEXITCODE

    $parts = $actual -split "Running the module again:", 2

    if ($exitCode -eq 0 -and
        $parts.Count -eq 2 -and
        $parts[0].Contains($ExpectedFirst) -and
        $parts[1].Contains($ExpectedSecond)) {

        Write-Host "PASS: $Name" -ForegroundColor Green
        $script:passed++
    }
    else {
        Write-Host "FAIL: $Name" -ForegroundColor Red
        Write-Host "Expected first: $ExpectedFirst"
        Write-Host "Expected second: $ExpectedSecond"
        Write-Host "Actual: $actual"
        $script:failed++
    }
}

Test-Recovery "13. Non-numeric input recovery" `
    "hello 3`n3 2`nPack Load Deliver`nPack Load`nLoad Deliver" `
    "Invalid input." `
    "Valid execution order:`nPack -> Load -> Deliver"

Test-Recovery "14. Negative input recovery" `
    "-3 2`n1 0`nPack" `
    "Invalid input." `
    "Valid execution order:`nPack"

Test-Recovery "15. Discard extra invalid input" `
    "hello 3 random text`n2 1`nPack Load`nPack Load" `
    "Invalid input." `
    "Valid execution order:`nPack -> Load"

Test-Recovery "16. Valid graph followed by cycle" `
    "3 2`nPack Load Deliver`nPack Load`nLoad Deliver`n3 3`nPack Load Deliver`nPack Load`nLoad Deliver`nDeliver Pack" `
    "Valid execution order:`nPack -> Load -> Deliver" `
    "Cycle detected.`nNo valid execution order exists."

Test-Recovery "17. Duplicate name recovery" `
    "4 0`nPack Pack Load Deliver`n2 1`nPack Load`nPack Load" `
    "Duplicate task name." `
    "Valid execution order:`nPack -> Load"

Test-Recovery "20. Unknown task recovery" `
    "3 1`nPack Load Deliver`nPack Cancel extra text`n2 1`nPack Load`nPack Load" `
    "Invalid task name." `
    "Valid execution order:`nPack -> Load"

Write-Host "`n===== RECOVERY TEST SUMMARY ====="
Write-Host "Passed: $passed" -ForegroundColor Green
Write-Host "Failed: $failed" -ForegroundColor Red
Write-Host "Total: $($passed + $failed)"