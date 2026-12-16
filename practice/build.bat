@echo off
rem Build every practice\*.cpp with g++ (MinGW). Output goes to <repo>\bin\practice\.
rem
rem Run this from anywhere: it switches to the repo root (one level above this file).
rem Keep this file ASCII-only: cmd.exe decodes .bat with the OEM codepage
rem (GBK on Chinese Windows), so UTF-8 Chinese text here would become garbage
rem and can even break parsing.

setlocal
cd /d "%~dp0.."
if not exist bin\practice mkdir bin\practice

set FAILED=0
for %%f in (practice\*.cpp) do (
	echo [build] %%~nf
	g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror -I include -finput-charset=UTF-8 -fexec-charset=GBK "%%f" -o "bin\practice\%%~nf.exe"
	if errorlevel 1 (
		echo [failed] %%~nf
		set FAILED=1
	)
)

if "%FAILED%"=="1" (
	echo.
	echo Some practice files failed to build.
	exit /b 1
)

echo.
echo Done. Executables are in bin\practice\