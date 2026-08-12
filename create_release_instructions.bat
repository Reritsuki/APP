@echo off
REM Инструкция по созданию GitHub Release
echo ========================================
echo   Создание GitHub Release
echo ========================================
echo.
echo Шаг 1: Создайте Personal Access Token
echo   1. Перейдите: https://github.com/settings/tokens
echo   2. Нажмите "Generate new token (classic)"
echo   3. Дайте название: "VectorDiagramTN Release"
echo   4. Отметьте права: repo (все)
echo   5. Нажмите "Generate token"
echo   6. Скопируйте токен (начинается с ghp_)
echo.
echo Шаг 2: Запустите скрипт создания релиза
echo   powershell -ExecutionPolicy Bypass -File create_github_release.ps1
echo.
echo Или создайте релиз вручную:
echo   1. Перейдите: https://github.com/Reritsuki/APP/releases/new
echo   2. Выберите тег: v1.0.0
echo   3. Название: VectorDiagramTN v1.0.0
echo   4. Скопируйте описание из README.md
echo   5. Перетащите файл: VectorDiagramTN_Portable_1.0.0.zip
echo   6. Нажмите "Publish release"
echo.
echo ========================================
pause
