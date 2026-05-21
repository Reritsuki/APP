# Скрипт для создания портативной версии VectorDiagramTN
# Автоматически копирует все необходимые DLL и файлы

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  VectorDiagramTN - Создание дистрибутива" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

$BuildDir = "build"
$ReleaseDir = "release"
$GtkBin = "C:\msys64\mingw64\bin"
$GtkLib = "C:\msys64\mingw64\lib"
$GtkShare = "C:\msys64\mingw64\share"

# 1. Сборка проекта
Write-Host "[1/7] Сборка проекта..." -ForegroundColor Yellow
Set-Location $BuildDir
& ninja
if ($LASTEXITCODE -ne 0) {
    Write-Host "Ошибка сборки!" -ForegroundColor Red
    Read-Host "Нажмите Enter для выхода"
    exit 1
}
Set-Location ..

# 2. Создание папки релиза
Write-Host "[2/7] Создание папки релиза..." -ForegroundColor Yellow
if (Test-Path $ReleaseDir) {
    Remove-Item -Recurse -Force $ReleaseDir
}
New-Item -ItemType Directory -Force -Path "$ReleaseDir\bin" | Out-Null
New-Item -ItemType Directory -Force -Path "$ReleaseDir\lib\gdk-pixbuf-2.0\2.10.0\loaders" | Out-Null
New-Item -ItemType Directory -Force -Path "$ReleaseDir\share\themes" | Out-Null
New-Item -ItemType Directory -Force -Path "$ReleaseDir\share\locale" | Out-Null

# 3. Копирование EXE
Write-Host "[3/7] Копирование исполняемого файла..." -ForegroundColor Yellow
Copy-Item "$BuildDir\VectorDiagramTN.exe" "$ReleaseDir\bin\" -Force
Write-Host "  ✓ VectorDiagramTN.exe" -ForegroundColor Green

# 4. Копирование DLL зависимостей
Write-Host "[4/7] Копирование DLL зависимостей..." -ForegroundColor Yellow

$dlls = @(
    # GTK3 основные
    "libgtk-3-0.dll", "libgdk-3-0.dll", "libglib-2.0-0.dll",
    "libgobject-2.0-0.dll", "libgio-2.0-0.dll", "libpango-1.0-0.dll",
    "libpangocairo-1.0-0.dll", "libpangowin32-1.0-0.dll", "libcairo-2.dll",
    "libcairo-gobject-2.dll", "libgdk_pixbuf-2.0-0.dll", "libatk-1.0-0.dll",
    "libharfbuzz-0.dll", "libfreetype-6.dll", "libfontconfig-1.dll",
    "libpixman-1-0.dll", "libintl-8.dll", "libiconv-2.dll",
    # Компилятор и runtime
    "libstdc++-6.dll", "libgcc_s_seh-1.dll", "libwinpthread-1.dll",
    # Системные библиотеки
    "libffi-8.dll", "libpcre2-8-0.dll", "zlib1.dll", "libbz2-1.dll", "libepoxy-0.dll",
    # Изображения и сжатие
    "libpng16-16.dll", "libzstd.dll", "liblzma-5.dll",
    "libbrotlicommon.dll", "libbrotlidec.dll", "libbrotlienc.dll",
    "libexpat-1.dll", "libxml2-16.dll", "libgraphite2.dll",
    "libthai-0.dll", "libdatrie-1.dll", "libsharpyuv-0.dll",
    "libwebp-7.dll", "libwebpdecoder-3.dll", "libwebpdemux-2.dll",
    "libwebpmux-3.dll", "libtiff-6.dll", "libjpeg-8.dll"
)

foreach ($dll in $dlls) {
    $src = Join-Path $GtkBin $dll
    if (Test-Path $src) {
        Copy-Item $src "$ReleaseDir\bin\" -Force
        Write-Host "  ✓ $dll" -ForegroundColor Green
    } else {
        Write-Host "  ✗ $dll (не найдено)" -ForegroundColor Red
    }
}

# 5. Копирование gdk-pixbuf loaders
Write-Host "[5/7] Копирование gdk-pixbuf loaders..." -ForegroundColor Yellow
$loadersSrc = Join-Path $GtkLib "gdk-pixbuf-2.0\2.10.0\loaders"
if (Test-Path $loadersSrc) {
    Get-ChildItem "$loadersSrc\*.dll" | ForEach-Object {
        Copy-Item $_.FullName "$ReleaseDir\lib\gdk-pixbuf-2.0\2.10.0\loaders\" -Force
        Write-Host "  ✓ $($_.Name)" -ForegroundColor Green
    }
    $cacheSrc = Join-Path $GtkLib "gdk-pixbuf-2.0\2.10.0\loaders.cache"
    if (Test-Path $cacheSrc) {
        Copy-Item $cacheSrc "$ReleaseDir\lib\gdk-pixbuf-2.0\2.10.0\" -Force
        Write-Host "  ✓ loaders.cache" -ForegroundColor Green
    }
}
$queryLoaders = Join-Path $GtkBin "gdk-pixbuf-query-loaders.exe"
if (Test-Path $queryLoaders) {
    Copy-Item $queryLoaders "$ReleaseDir\bin\" -Force
    Write-Host "  ✓ gdk-pixbuf-query-loaders.exe" -ForegroundColor Green
}

# 6. Копирование тем GTK
Write-Host "[6/7] Копирование тем GTK..." -ForegroundColor Yellow
$themesSrc = Join-Path $GtkShare "themes"
if (Test-Path $themesSrc) {
    Get-ChildItem $themesSrc -Directory | ForEach-Object {
        Copy-Item $_.FullName "$ReleaseDir\share\themes\" -Recurse -Force -ErrorAction SilentlyContinue
        Write-Host "  ✓ $($_.Name)" -ForegroundColor Green
    }
}

# 7. Копирование документации и создание init.bat
Write-Host "[7/7] Создание документации..." -ForegroundColor Yellow
Copy-Item "README.md" "$ReleaseDir\" -Force -ErrorAction SilentlyContinue
Copy-Item "INSTALL.md" "$ReleaseDir\" -Force -ErrorAction SilentlyContinue

$initBat = @"
@echo off
set SCRIPT_DIR=%~dp0
set APP_DIR=%SCRIPT_DIR%bin
set GTK_DATA_PREFIX=%APP_DIR%\..
set GTK_EXE_PREFIX=%APP_DIR%\..
set GTK_LIBDIR=%APP_DIR%\..
set GDK_PIXBUF_MODULE_FILE=%APP_DIR%\..\lib\gdk-pixbuf-2.0\2.10.0\loaders.cache
set GDK_PIXBUF_MODULEDIR=%APP_DIR%\..\lib\gdk-pixbuf-2.0\2.10.0\loaders
cd /d "%APP_DIR%"
start VectorDiagramTN.exe
"@
Set-Content -Path "$ReleaseDir\init.bat" -Value $initBat -Encoding ASCII

Write-Host "  ✓ README.md" -ForegroundColor Green
Write-Host "  ✓ INSTALL.md" -ForegroundColor Green
Write-Host "  ✓ init.bat" -ForegroundColor Green

# 8. Создание ZIP архива
Write-Host ""
Write-Host "[8/8] Создание ZIP архива..." -ForegroundColor Yellow

$zipName = "VectorDiagramTN_Portable_1.0.0.zip"
if (Test-Path $zipName) {
    Remove-Item $zipName -Force
}
Compress-Archive -Path "$ReleaseDir\*" -DestinationPath $zipName -Force

$size = (Get-Item $zipName).Length / 1MB
Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Готово!" -ForegroundColor Green
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "Портативная версия: $zipName ($('{0:F1}' -f $size) МБ)" -ForegroundColor White
Write-Host "Папка с файлами: $ReleaseDir\" -ForegroundColor White
Write-Host ""
Write-Host "Для запуска:" -ForegroundColor Yellow
Write-Host "  1. Распакуйте ZIP архив" -ForegroundColor Yellow
Write-Host "  2. Запустите init.bat" -ForegroundColor Yellow
Write-Host ""
Read-Host "Нажмите Enter для выхода"
