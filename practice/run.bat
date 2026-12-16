@echo off
rem Run one practice executable and keep the window open (pause at the end).
rem
rem Usage:
rem   practice\run.bat search_compare      (from anywhere in a terminal)
rem   or double-click run.bat in Explorer and pick a name when prompted.
rem
rem Keep this file ASCII-only (cmd.exe decodes .bat with the OEM codepage).

setlocal
cd /d "%~dp0.."

set NAME=%~1
if "%NAME%"=="" (
	echo Usage: practice\run.bat ^<name^>
	echo.
	echo Available:
	for %%f in (bin\practice\*.exe) do echo   %%~nf
	echo.
	set /p NAME=Which one? 
)
if "%NAME%"=="" exit /b 1

if not exist "bin\practice\%NAME%.exe" (
	echo.
	echo No such executable: bin\practice\%NAME%.exe
	echo Run practice\build.bat first.
	echo.
	pause
	exit /b 1
)

echo Running bin\practice\%NAME%.exe ...
echo.
"bin\practice\%NAME%.exe"
echo.
pause
