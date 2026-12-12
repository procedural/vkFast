@echo off

call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat"

setlocal EnableDelayedExpansion

cd ..

for /d %%D in (*) do (
    pushd "%%D" || exit /b 1
    cd

    set "main_c_success=1"
    set "main_cpp_success=1"

    if exist "vs2019\build_c.bat" (
        cd vs2019\
        call build_c.bat
        set "main_c_success=!errorlevel!"
        cd ..
    )

    if exist "vs2019\build_cpp.bat" (
        cd vs2019\
        call build_cpp.bat
        set "main_cpp_success=!errorlevel!"
        cd ..
    )

    if !main_c_success! equ 0 (
        call :print_success
    ) else if !main_cpp_success! equ 0 (
        call :print_success
    ) else (
        call :print_failure
        popd
        exit /b 1
    )

    popd
)

pause
exit /b 0

:print_success
for /f %%A in ('echo prompt $E ^| cmd') do set "ESC=%%A"
echo %ESC%[97;42m Success %ESC%[0m
exit /b 0

:print_failure
for /f %%A in ('echo prompt $E ^| cmd') do set "ESC=%%A"
echo %ESC%[97;41m Failure %ESC%[0m
pause
exit /b 0
