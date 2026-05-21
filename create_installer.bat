@echo off
REM Скрипт для подготовки файлов и создания установщика VectorDiagramTN
REM Требуется: CMake, Ninja, Inno Setup (https://jrsoftware.org/isdl.php)

echo ========================================
echo   VectorDiagramTN - Создание установщика
echo ========================================
echo.

REM 1. Сборка проекта
echo [1/4] Сборка проекта...
cd build
call ninja
if errorlevel 1 (
    echo Ошибка сборки!
    pause
    exit /b 1
)
echo.

REM 2. Копирование DLL зависимостей GTK3
echo [2/4] Копирование DLL зависимостей...
if not exist "dll_deps" mkdir dll_deps

REM Копируем основные DLL из MinGW/MSYS2
set GTK_BIN=C:\msys64\mingw64\bin

REM Копируем DLL с проверкой существования
for %%f in (
    libgtk-3-0.dll
    libgdk-3-0.dll
    libglib-2.0-0.dll
    libgobject-2.0-0.dll
    libgio-2.0-0.dll
    libpango-1.0-0.dll
    libpangocairo-1.0-0.dll
    libpangowin32-1.0-0.dll
    libcairo-2.dll
    libcairo-gobject-2.dll
    libgdk_pixbuf-2.0-0.dll
    libatk-1.0-0.dll
    libharfbuzz-0.dll
    libfreetype-6.dll
    libfontconfig-1.dll
    libpng16.dll
    libpixman-1-0.dll
    libintl-8.dll
    libiconv-2.dll
    libstdc++-6.dll
    libgcc_s_seh-1.dll
    libwinpthread-1.dll
    libffi-8.dll
    libpcre2-8-0.dll
    zlib1.dll
    libbz2-1.dll
    libepoxy-0.dll
    libzstd.dll
    liblzma-5.dll
    libbrotlicommon.dll
    libbrotlidec.dll
    libbrotlienc.dll
    libexpat-1.dll
    libxml2-16.dll
    libgraphite2.dll
    libthai-0.dll
    libdatrie-1.dll
    libsharpyuv-0.dll
    libwebp-7.dll
    libwebpdecoder-3.dll
    libwebpdemux-2.dll
    libwebpmux-3.dll
    libtiff-6.dll
    libjpeg-8.dll
) do (
    if exist "%GTK_BIN%\%%f" (
        copy /Y "%GTK_BIN%\%%f" dll_deps\ >nul 2>&1
        echo   ✓ %%f
    ) else (
        echo   ✗ %%f (не найдено)
    )
)
echo.

REM Копируем DLL в папку bin для установщика
echo [3/4] Копирование DLL в папку bin...
copy /Y dll_deps\*.dll bin\ >nul 2>&1
echo.

REM 4. Создание установщика через Inno Setup
echo [4/4] Создание установщика...
cd ..
if exist "C:\Program Files (x86)\Inno Setup 6\iscc.exe" (
    "C:\Program Files (x86)\Inno Setup 6\iscc.exe" VectorDiagramTN.iss
    if errorlevel 1 (
        echo.
        echo Ошибка компиляции установщика!
        echo Убедитесь, что Inno Setup установлен: https://jrsoftware.org/isdl.php
        pause
        exit /b 1
    )
    echo.
    echo ========================================
    echo   Установщик создан:
    echo   build\installer_output\VectorDiagramTN_Setup_1.0.0.exe
    echo ========================================
) else if exist "C:\Program Files\Inno Setup 6\iscc.exe" (
    "C:\Program Files\Inno Setup 6\iscc.exe" VectorDiagramTN.iss
    if errorlevel 1 (
        echo.
        echo Ошибка компиляции установщика!
        pause
        exit /b 1
    )
    echo.
    echo ========================================
    echo   Установщик создан:
    echo   build\installer_output\VectorDiagramTN_Setup_1.0.0.exe
    echo ========================================
) else (
    echo Inno Setup не найден!
    echo Установите Inno Setup с: https://jrsoftware.org/isdl.php
    echo.
    echo Альтернатива: создайте ZIP архив вручную из папки build:
    echo   - VectorDiagramTN.exe
    echo   - Все DLL из папки dll_deps
    echo.
)

echo.
pause
