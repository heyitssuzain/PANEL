@echo off
echo Building Free Fire Headshot Panel APK...

REM Check if gradlew.bat exists
if not exist "gradlew.bat" (
    echo Error: gradlew.bat file not found!
    exit /b 1
)

echo Granting execute permissions...
call chmod +x gradlew.bat

echo Building release APK...
call gradlew.bat assembleRelease

if %ERRORLEVEL% EQU 0 (
    echo Build successful!
    echo APK is located at: app\build\outputs\apk\release\app-release-unsigned.apk
) else (
    echo Build failed!
    exit /b 1
)

echo Build process completed.