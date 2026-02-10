@echo off
echo === Setting up VS2022 environment ===
call "C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\Tools\VsDevCmd.bat" -arch=x64

echo === Setting Vulkan SDK ===
set VULKAN_SDK=C:\VulkanSDK\1.4.341.1

echo === CMake Configure ===
cd /d d:\github\vulkan-win64\GLBViewer
cmake -B build -S . -G "Visual Studio 17 2022" -A x64
if errorlevel 1 (
    echo === CMAKE CONFIGURE FAILED ===
    pause
    exit /b 1
)

echo === CMake Build ===
cmake --build build --config Release
if errorlevel 1 (
    echo === BUILD FAILED ===
    pause
    exit /b 1
)

echo === BUILD SUCCESS ===
pause
