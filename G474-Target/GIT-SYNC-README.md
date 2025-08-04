# Git Sync Scripts for STM32G474 Project

This directory contains automated scripts to simplify the git sync process for the STM32G474 project.

## Available Scripts

### 1. `git-sync.bat` (Windows Batch Script)
Simple batch script for basic git sync operations.

**Usage:**
```cmd
git-sync.bat
```

**Features:**
- Interactive prompts for confirmation
- Step-by-step progress indication
- Error handling with user-friendly messages
- Automatic commit message generation

### 2. `git-sync.ps1` (PowerShell Script)
Advanced PowerShell script with additional features.

**Usage:**
```powershell
# Basic usage
.\git-sync.ps1

# With custom commit message
.\git-sync.ps1 -CommitMessage "Update ADC configuration"

# Force mode (no prompts)
.\git-sync.ps1 -Force

# Quiet mode (minimal output)
.\git-sync.ps1 -Quiet
```

**Features:**
- Colored output for better readability
- Command-line parameters for automation
- Advanced error handling
- Force and quiet modes
- Detailed status reporting

## What the Scripts Do

Both scripts perform the following operations:

1. **Check Repository**: Verify we're in a git repository
2. **Show Status**: Display current git status
3. **User Confirmation**: Ask for user approval (unless force mode)
4. **Add Changes**: Stage all modified files
5. **Commit Changes**: Create a commit with user-provided or default message
6. **Pull Remote**: Fetch and merge remote changes
7. **Push Changes**: Push local commits to remote repository

## Error Handling

The scripts include comprehensive error handling for:
- Not being in a git repository
- Network connectivity issues
- Authentication problems
- Merge conflicts
- Push/pull failures

## Usage Examples

### Quick Sync (Batch)
```cmd
# Double-click git-sync.bat or run from command line
git-sync.bat
```

### Automated Sync (PowerShell)
```powershell
# For CI/CD or automated workflows
.\git-sync.ps1 -Force -Quiet -CommitMessage "Auto sync $(Get-Date)"
```

### Interactive Sync (PowerShell)
```powershell
# Full interactive experience with colored output
.\git-sync.ps1
```

## Requirements

- Git installed and configured
- PowerShell 5.0+ (for PowerShell script)
- Windows (for batch script)
- Proper git credentials configured

## Troubleshooting

### Common Issues

1. **Authentication Errors**
   - Ensure git credentials are properly configured
   - Check if you have access to the remote repository

2. **Merge Conflicts**
   - The scripts will warn about conflicts
   - Resolve conflicts manually before running the script again

3. **Network Issues**
   - Check internet connectivity
   - Verify remote repository accessibility

### Getting Help

If you encounter issues:
1. Check the git status manually: `git status`
2. Verify remote configuration: `git remote -v`
3. Test connectivity: `git fetch origin`

## Script Customization

You can modify the scripts to:
- Change the default commit message
- Add additional git operations
- Customize error messages
- Add logging functionality

## Security Notes

- The scripts will stage ALL changes in the repository
- Review changes before running the scripts
- Use the interactive mode for important changes
- Consider using `git-sync.ps1 -Quiet` for automated workflows 