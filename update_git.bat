@echo off
chcp 65001 >nul
setlocal enabledelayedexpansion
title 智能桌面宠物 - Git 一键提交上传
cd /d "%~dp0"

echo ========================================
echo    智能桌面宠物 - Git 一键提交上传
echo ========================================
echo.

:: 生成提交说明（格式：Auto update 2026-08-08 14:30:05）
for /f %%i in ('powershell -NoProfile -Command "Get-Date -Format 'yyyy-MM-dd HH:mm:ss'"') do set TS=%%i
set MSG=Auto update %TS%

:: 检查是否有改动
git status --porcelain >nul 2>&1
set HAS_CHANGES=0
for /f %%i in ('git status --porcelain 2^>nul ^| find /c /v ""') do set HAS_CHANGES=%%i

if "%HAS_CHANGES%"=="0" (
    echo [提示] 没有检测到任何改动，跳过提交。
    echo.
    pause
    exit /b 0
)

:: 暂存所有改动
echo [1/3] git add ...
git add -A
if errorlevel 1 goto :error

:: 提交（提交者使用 git 全局配置，即你自己，不含 AI 署名）
echo [2/3] git commit -m "%MSG%"
git commit -m "%MSG%"
if errorlevel 1 goto :error

:: 推送到 GitHub
echo [3/3] git push ...
git push
if errorlevel 1 goto :error

echo.
echo ========================================
echo    提交上传成功！%MSG%
echo ========================================
echo.
pause
exit /b 0

:error
echo.
echo [错误] 操作失败，请检查上方输出信息。
echo.
pause
exit /b 1
