$passed = 0
$failed = 0

function Test-Case {
    param(
        [string]$Name,
        [string]$InputData,
        [string]$Expected
    )

    $InputData | Set-Content -Encoding ASCII test_input.txt

    $actual = (cmd /c ".\test_scheduling.exe < test_input.txt") -join "`n"
    $exitCode = $LASTEXITCODE

    if ($exitCode -eq 0 -and $actual.Contains($Expected)) {
        Write-Host "PASS: $Name" -ForegroundColor Green
        $script:passed++
    }
    else {
        Write-Host "FAIL: $Name" -ForegroundColor Red
        Write-Host "Expected: $Expected"
        Write-Host "Actual: $actual"
        $script:failed++
    }
}

Test-Case "1. Official valid graph" `
    "5 5`nConfirm Pack Prepare Load Deliver`nConfirm Pack`nConfirm Prepare`nPack Load`nPrepare Load`nLoad Deliver" `
    "Valid execution order:`nConfirm -> Pack -> Prepare -> Load -> Deliver"

Test-Case "2. Official cyclic graph" `
    "3 3`nPack Load Deliver`nPack Load`nLoad Deliver`nDeliver Pack" `
    "Cycle detected.`nNo valid execution order exists."

Test-Case "3. No dependencies" `
    "4 0`nA B C D" `
    "Valid execution order:`nA -> B -> C -> D"

Test-Case "4. Single task" `
    "1 0`nConfirm" `
    "Valid execution order:`nConfirm"

Test-Case "5. Partial cycle" `
    "4 3`nA B C D`nA B`nC D`nD C" `
    "Cycle detected.`nNo valid execution order exists."

Test-Case "6. Original delivery scenario" `
    "6 6`nDeliver Pack ReceiveOrder CheckStock AssignDriver PrintLabel`nReceiveOrder Pack`nCheckStock Pack`nPack AssignDriver`nPack PrintLabel`nAssignDriver Deliver`nPrintLabel Deliver" `
    "Valid execution order:`nReceiveOrder -> CheckStock -> Pack -> AssignDriver -> PrintLabel -> Deliver"

Test-Case "7. Negative tasks" `
    "-3 2" `
    "Invalid input."

Test-Case "8. Negative dependencies" `
    "3 -2" `
    "Invalid input."

Test-Case "9. Non-numeric input" `
    "hello 3" `
    "Invalid input."

Test-Case "10. Duplicate task names" `
    "3 0`nPack Load Pack" `
    "Duplicate task name."

Test-Case "11. Unknown task name" `
    "3 1`nPack Load Deliver`nPack Cancel" `
    "Invalid task name."

Test-Case "12. Self-dependency" `
    "1 1`nPack`nPack Pack" `
    "Cycle detected.`nNo valid execution order exists."

Test-Case "18. Missing task names" `
    "3 0`nPack Load" `
    "Enter task names:`nInvalid input."

Test-Case "19. Incomplete dependency" `
    "2 1`nPack Load`nPack" `
    "Enter dependencies:`nInvalid input."

Write-Host "`n===== TEST SUMMARY ====="
Write-Host "Passed: $passed" -ForegroundColor Green
Write-Host "Failed: $failed" -ForegroundColor Red
Write-Host "Total: $($passed + $failed)"