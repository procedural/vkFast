@echo off
for /f %%A in ('echo prompt $E ^| cmd') do set "ESC=%%A"

..\..\..\c2\c2 -C C:\RedGpuSDK\redgpu.c
if %ERRORLEVEL% neq 0 goto error

..\..\..\c2\c2 -C C:\RedGpuSDK\redgpu_2.c
if %ERRORLEVEL% neq 0 goto error

..\..\..\c2\c2 -C C:\RedGpuSDK\redgpu_32.c
if %ERRORLEVEL% neq 0 goto error

..\..\..\c2\c2 -C ..\..\vkfast.c
if %ERRORLEVEL% neq 0 goto error

..\..\..\c2\c2 -C "..\..\examples\02 150 Lines Of Code\main.c" ..\..\vkfast.c C:\RedGpuSDK\redgpu.c C:\RedGpuSDK\redgpu_2.c
if %ERRORLEVEL% neq 0 goto error

echo %ESC%[97;42m SUCCESS %ESC%[0m
pause
exit /b 0

:error
echo %ESC%[97;41m ERROR (Code: %ERRORLEVEL%) %ESC%[0m
pause
exit /b %ERRORLEVEL%
