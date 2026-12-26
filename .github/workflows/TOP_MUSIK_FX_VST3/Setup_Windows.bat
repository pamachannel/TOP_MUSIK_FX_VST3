@echo off
chcp 65001 >nul
title TOP MUSIK FX - Installation simple Windows
echo ======================================================
echo    TOP MUSIK FX - Assistant d'installation VST3
echo    Reverse · Pause/Brake · Reverb
echo ======================================================
echo.

net session >nul 2>&1
if %errorlevel% neq 0 (
    echo Demande des droits administrateur pour copier le plugin VST3...
    powershell -Command "Start-Process '%~f0' -Verb RunAs"
    exit /b
)

set "DEST=C:\Program Files\Common Files\VST3\TOP MUSIK FX.vst3"

if exist "%~dp0TOP MUSIK FX.vst3" (
    echo Copie du plugin vers : %DEST%
    mkdir "%DEST%" >nul 2>&1
    xcopy /E /I /Y "%~dp0TOP MUSIK FX.vst3\*" "%DEST%\" >nul
    echo.
    echo [SUCCES] TOP MUSIK FX est installe !
    echo Ouvrez Cubase, FL Studio, Ableton Live ou Reaper et scannez vos plugins VST3.
    echo.
    pause
    exit /b 0
)

if exist "%~dp0build\TopMusikFX_artefacts\Release\VST3\TOP MUSIK FX.vst3" (
    echo Copie du plugin compile vers : %DEST%
    mkdir "%DEST%" >nul 2>&1
    xcopy /E /I /Y "%~dp0build\TopMusikFX_artefacts\Release\VST3\TOP MUSIK FX.vst3\*" "%DEST%\" >nul
    echo.
    echo [SUCCES] TOP MUSIK FX est installe !
    pause
    exit /b 0
)

echo [INFO] Le fichier "TOP MUSIK FX.vst3" n'est pas encore compile dans ce dossier.
echo Solution SANS CODER :
echo 1. Creez un compte gratuit sur github.com
echo 2. Envoyez ce dossier dans un nouveau depot GitHub
echo 3. Ouvrez l'onglet "Actions" et telechargez "TOP_MUSIK_FX_Setup.exe"
echo.
pause
