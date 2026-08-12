@echo off
REM Скрипт инициализации для портативной версии VectorDiagramTN
REM Запустите этот скрипт перед запуском приложения

echo ========================================
echo   VectorDiagramTN - Инициализация
echo ========================================
echo.

REM Определяем папку скрипта
set SCRIPT_DIR=%~dp0
set APP_DIR=%SCRIPT_DIR%bin

REM Настройка переменных окружения для GTK
set GTK_DATA_PREFIX=%APP_DIR%\..
set GTK_EXE_PREFIX=%APP_DIR%\..
set GTK_LIBDIR=%APP_DIR%\..
set GTK_LOCALEDIR=%APP_DIR%\..\share\locale
set GTK_THEMEDIR=%APP_DIR%\..\share\themes
set GDK_PIXBUF_MODULE_FILE=%APP_DIR%\..\lib\gdk-pixbuf-2.0\2.10.0\loaders.cache
set GDK_PIXBUF_MODULEDIR=%APP_DIR%\..\lib\gdk-pixbuf-2.0\2.10.0\loaders
set PANGO_SYSCONFDIR=%APP_DIR%\..\etc\pango
set FONTCONFIG_PATH=%APP_DIR%\..\etc\fontconfig
set FONTCONFIG_FILE=fonts.conf

echo Переменные окружения настроены.
echo.
echo Запуск приложения...
echo.

REM Запуск приложения
cd /d "%APP_DIR%"
start VectorDiagramTN.exe

echo Приложение запущено!
echo.
pause
