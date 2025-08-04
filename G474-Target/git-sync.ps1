# Git Sync Script for STM32G474 Project
# PowerShell Version

param(
    [string]$CommitMessage = "",
    [switch]$Force = $false,
    [switch]$Quiet = $false
)

function Write-ColorOutput {
    param(
        [string]$Message,
        [string]$Color = "White"
    )
    if (-not $Quiet) {
        Write-Host $Message -ForegroundColor $Color
    }
}

function Test-GitRepository {
    try {
        git status | Out-Null
        return $true
    }
    catch {
        return $false
    }
}

function Get-GitStatus {
    try {
        $status = git status --porcelain
        return $status
    }
    catch {
        return $null
    }
}

# Main execution
Write-ColorOutput "========================================" "Cyan"
Write-ColorOutput "Git Sync Script for STM32G474 Project" "Cyan"
Write-ColorOutput "PowerShell Version" "Cyan"
Write-ColorOutput "========================================" "Cyan"
Write-ColorOutput ""

# Check if we're in a git repository
if (-not (Test-GitRepository)) {
    Write-ColorOutput "ERROR: Not in a git repository!" "Red"
    Write-ColorOutput "Please run this script from the project root directory." "Yellow"
    Read-Host "Press Enter to exit"
    exit 1
}

# Show current status
Write-ColorOutput "Checking current git status..." "Yellow"
$status = Get-GitStatus
if ($status) {
    Write-ColorOutput "Modified files:" "Yellow"
    $status | ForEach-Object { Write-ColorOutput "  $_" "Gray" }
} else {
    Write-ColorOutput "No changes detected." "Green"
}
Write-ColorOutput ""

# Ask for confirmation unless force flag is used
if (-not $Force) {
    $confirm = Read-Host "Do you want to sync changes? (y/n)"
    if ($confirm -ne "y" -and $confirm -ne "Y") {
        Write-ColorOutput "Sync cancelled by user." "Yellow"
        exit 0
    }
}

Write-ColorOutput ""
Write-ColorOutput "========================================" "Cyan"
Write-ColorOutput "Starting Git Sync Process..." "Cyan"
Write-ColorOutput "========================================" "Cyan"

# Step 1: Add all changes
Write-ColorOutput "[1/4] Adding all changes to staging area..." "Yellow"
try {
    git add .
    if ($LASTEXITCODE -eq 0) {
        Write-ColorOutput "✓ Changes added successfully" "Green"
    } else {
        throw "Failed to add changes"
    }
}
catch {
    Write-ColorOutput "ERROR: Failed to add changes!" "Red"
    Write-ColorOutput $_.Exception.Message "Red"
    Read-Host "Press Enter to exit"
    exit 1
}

# Step 2: Check if there are changes to commit
try {
    git diff --cached --quiet
    if ($LASTEXITCODE -eq 0) {
        Write-ColorOutput "No changes to commit." "Yellow"
        Write-ColorOutput ""
        Write-ColorOutput "========================================" "Cyan"
        Write-ColorOutput "Checking for remote updates..." "Cyan"
        Write-ColorOutput "========================================" "Cyan"
    } else {
        # Get commit message
        if ([string]::IsNullOrEmpty($CommitMessage)) {
            $CommitMessage = Read-Host "Enter commit message (or press Enter for default)"
            if ([string]::IsNullOrEmpty($CommitMessage)) {
                $CommitMessage = "Update project files - Auto sync"
            }
        }

        # Commit changes
        Write-ColorOutput "[2/4] Committing changes..." "Yellow"
        git commit -m $CommitMessage
        if ($LASTEXITCODE -eq 0) {
            Write-ColorOutput "✓ Changes committed successfully" "Green"
        } else {
            throw "Failed to commit changes"
        }
    }
}
catch {
    Write-ColorOutput "ERROR: Failed to commit changes!" "Red"
    Write-ColorOutput $_.Exception.Message "Red"
    Read-Host "Press Enter to exit"
    exit 1
}

# Step 3: Pull remote changes
Write-ColorOutput "[3/4] Pulling remote changes..." "Yellow"
try {
    git pull origin main
    if ($LASTEXITCODE -eq 0) {
        Write-ColorOutput "✓ Remote changes pulled successfully" "Green"
    } else {
        Write-ColorOutput "WARNING: Failed to pull remote changes!" "Yellow"
        Write-ColorOutput "This might be due to conflicts or network issues." "Yellow"
        Write-ColorOutput "You may need to resolve conflicts manually." "Yellow"
        
        if (-not $Force) {
            $continue = Read-Host "Continue with push anyway? (y/n)"
            if ($continue -ne "y" -and $continue -ne "Y") {
                Write-ColorOutput "Sync cancelled." "Yellow"
                exit 1
            }
        }
    }
}
catch {
    Write-ColorOutput "WARNING: Error during pull operation" "Yellow"
    Write-ColorOutput $_.Exception.Message "Yellow"
}

# Step 4: Push changes
Write-ColorOutput "[4/4] Pushing changes to remote..." "Yellow"
try {
    git push origin main
    if ($LASTEXITCODE -eq 0) {
        Write-ColorOutput "✓ Changes pushed successfully" "Green"
    } else {
        throw "Failed to push changes"
    }
}
catch {
    Write-ColorOutput "ERROR: Failed to push changes!" "Red"
    Write-ColorOutput "This might be due to authentication issues or conflicts." "Red"
    Write-ColorOutput $_.Exception.Message "Red"
    Read-Host "Press Enter to exit"
    exit 1
}

# Success message
Write-ColorOutput ""
Write-ColorOutput "========================================" "Green"
Write-ColorOutput "Git Sync Completed Successfully!" "Green"
Write-ColorOutput "========================================" "Green"
Write-ColorOutput ""
Write-ColorOutput "Summary:" "White"
Write-ColorOutput "- Local changes committed" "White"
Write-ColorOutput "- Remote changes pulled (if any)" "White"
Write-ColorOutput "- Local changes pushed to remote" "White"
Write-ColorOutput ""
Write-ColorOutput "Your repository is now in sync with the remote." "Green"
Write-ColorOutput ""

if (-not $Quiet) {
    Read-Host "Press Enter to exit"
} 