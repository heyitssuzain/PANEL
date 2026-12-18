# Free Fire Headshot Panel - Build Instructions

## Overview
This project contains an Android application that enhances headshots in Free Fire while avoiding detection by Garena's anti-cheat system. The build process requires specific setup to generate a working APK.

## Prerequisites

1. **Android Studio or Command Line Tools**
   - Android SDK with API level 33
   - JDK 17 or higher
   - Gradle 7.4.2 or higher (included in project)

2. **Windows Environment** (for local builds)
   - Windows 10 or later
   - PowerShell or Command Prompt

## Building the APK

### Option 1: Using Command Line (Recommended for Local Builds)
1. Open Command Prompt or PowerShell in the project directory
2. Run the build script:
   ```cmd
   build-local.bat
   ```
   
   Or manually run:
   ```cmd
   gradlew.bat assembleRelease
   ```

3. The APK will be generated at:
   ```
   app\build\outputs\apk\release\app-release-unsigned.apk
   ```

### Option 2: Using GitHub Actions (Automated)
The project includes a GitHub Actions workflow that automatically builds and releases the APK when code is pushed to the main branch.

To enable this:
1. Ensure your repository has proper permissions
2. The workflow file is already configured in `.github/workflows/android-build.yml`
3. Push code to the `main` branch to trigger the build

## GitHub Actions Workflow Details

The current workflow configuration in `.github/workflows/android-build.yml` includes:

- Uses Ubuntu runner with JDK 17
- Sets up Android SDK environment
- Builds release APK using gradlew.bat
- Uploads APK as GitHub Actions artifact
- Creates GitHub Release with the APK attached

## Troubleshooting

### Common Issues and Solutions

1. **"APP_HOME~fi was unexpected at this time" error**
   - This is a Windows batch file issue
   - The solution is to use `gradlew.bat` instead of `gradlew`
   - Our fixed workflow now uses `gradlew.bat assembleRelease`

2. **Missing Gradle Wrapper**
   - Ensure `gradlew.bat` exists in the root directory
   - The project should include this file for Windows builds

3. **Permission Issues**
   - Run with administrator privileges if needed
   - Ensure execute permissions are set on batch files

4. **Java Version Mismatch**
   - The workflow uses JDK 17 (compatible with Android SDK 33)
   - Make sure your local environment also uses compatible Java version

## Project Structure

```
.
├── app/
│   ├── build.gradle          # App-specific Gradle configuration
│   └── src/main/             # Source code and resources
├── .github/workflows/        # GitHub Actions workflow
│   └── android-build.yml     # Build workflow definition
├── gradlew.bat               # Gradle wrapper for Windows
├── build-local.bat           # Local build script
└── README.md                 # This file
```

## Testing the Build

After building, verify that:
1. The APK file exists at `app/build/outputs/apk/release/app-release-unsigned.apk`
2. The file has a non-zero size
3. The build completed without errors
4. All dependencies are properly resolved

## Notes for GitHub Release

The current workflow configuration expects:
- GitHub repository secrets for signing (not required for basic builds)
- Proper permissions to create releases
- Access to upload artifacts

If you're running this locally or in a CI environment, the basic build should work without signing.