# Скрипт для создания GitHub Release
# Требует: GitHub Personal Access Token с правами repo

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Создание GitHub Release" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Настройки
$Owner = "Reritsuki"
$Repo = "APP"
$Tag = "v1.0.0"
$ReleaseName = "VectorDiagramTN v1.0.0"
$ZipFile = "VectorDiagramTN_Portable_1.0.0.zip"

# Проверка наличия ZIP файла
if (-not (Test-Path $ZipFile)) {
    Write-Host "Ошибка: $ZipFile не найден!" -ForegroundColor Red
    Write-Host "Сначала запустите: create_release.ps1" -ForegroundColor Yellow
    Read-Host "Нажмите Enter для выхода"
    exit 1
}

# Запрос токена
$Token = Read-Host "Введите GitHub Personal Access Token (или нажмите Enter для пропуска)"
if ([string]::IsNullOrWhiteSpace($Token)) {
    Write-Host ""
    Write-Host "Токен не указан. Создание релиза через веб-интерфейс:" -ForegroundColor Yellow
    Write-Host ""
    Write-Host "1. Перейдите: https://github.com/$Owner/$Repo/releases/new" -ForegroundColor White
    Write-Host "2. Выберите тег: $Tag" -ForegroundColor White
    Write-Host "3. Название: $ReleaseName" -ForegroundColor White
    Write-Host "4. Описание:" -ForegroundColor White
    Write-Host ""
    Write-Host "   ### Функциональность" -ForegroundColor Gray
    Write-Host "   - Векторная диаграмма трансформатора напряжения" -ForegroundColor Gray
    Write-Host "   - 12 схем подключения" -ForegroundColor Gray
    Write-Host "   - Настройка заземления фазы" -ForegroundColor Gray
    Write-Host "   - Коэффициент трансформации" -ForegroundColor Gray
    Write-Host "   - Интерактивная диаграмма с масштабированием" -ForegroundColor Gray
    Write-Host ""
    Write-Host "   ### Портативная версия включает:" -ForegroundColor Gray
    Write-Host "   - 44 DLL зависимостей GTK3" -ForegroundColor Gray
    Write-Host "   - 15 gdk-pixbuf loaders" -ForegroundColor Gray
    Write-Host "   - Темы GTK" -ForegroundColor Gray
    Write-Host "   - Скрипт инициализации" -ForegroundColor Gray
    Write-Host ""
    Write-Host "5. Перетащите файл: $ZipFile" -ForegroundColor White
    Write-Host ""
    Read-Host "Нажмите Enter для выхода"
    exit 0
}

# Создание релиза через API
Write-Host ""
Write-Host "Создание релиза..." -ForegroundColor Yellow

$Headers = @{
    "Authorization" = "token $Token"
    "Accept" = "application/vnd.github.v3+json"
}

$Body = @{
    tag_name = $Tag
    name = $ReleaseName
    body = @"
## Функциональность
- Векторная диаграмма трансформатора напряжения
- 12 схем подключения
- Настройка заземления фазы (A, B, C)
- Коэффициент трансформации (1/√3, 1, √3, 5)
- Интерактивная диаграмма с масштабированием и перетаскиванием
- Автоматический пересчет при изменении параметров

## Портативная версия включает
- **44 DLL** зависимостей GTK3
- **15 gdk-pixbuf loaders** (PNG, JPEG, TIFF, WebP, BMP, GIF, ICO и др.)
- Темы GTK (Default, Emacs)
- Скрипт инициализации `init.bat`
- Документация (README.md, INSTALL.md)

## Установка
1. Распакуйте ZIP архив
2. Запустите `init.bat`
3. Приложение запустится со всеми необходимыми библиотеками

## Системные требования
- Windows 7 или новее
- 64-разрядная система
- 50 МБ свободного места
"@
    draft = $false
    prerelease = $false
} | ConvertTo-Json

try {
    $Response = Invoke-RestMethod -Uri "https://api.github.com/repos/$Owner/$Repo/releases" -Method Post -Headers $Headers -Body $Body -ContentType "application/json"
    
    Write-Host "✓ Релиз создан!" -ForegroundColor Green
    Write-Host "  URL: $($Response.html_url)" -ForegroundColor White
    Write-Host ""
    
    # Загрузка ZIP файла
    Write-Host "Загрузка ZIP архива..." -ForegroundColor Yellow
    
    $ZipHeaders = @{
        "Authorization" = "token $Token"
        "Accept" = "application/vnd.github.v3+json"
        "Content-Type" = "application/zip"
    }
    
    $ZipContent = [System.IO.File]::ReadAllBytes((Resolve-Path $ZipFile))
    
    $UploadResponse = Invoke-RestMethod -Uri "https://uploads.github.com/repos/$Owner/$Repo/releases/$($Response.id)/assets?name=$ZipFile" -Method Post -Headers $ZipHeaders -Body $ZipContent
    
    Write-Host "✓ ZIP архив загружен!" -ForegroundColor Green
    Write-Host "  URL: $($UploadResponse.browser_download_url)" -ForegroundColor White
    Write-Host ""
    Write-Host "========================================" -ForegroundColor Cyan
    Write-Host "  Готово!" -ForegroundColor Green
    Write-Host "========================================" -ForegroundColor Cyan
    
} catch {
    Write-Host "Ошибка создания релиза!" -ForegroundColor Red
    Write-Host $_.Exception.Message -ForegroundColor Red
    Write-Host ""
    Write-Host "Альтернатива: создайте релиз вручную:" -ForegroundColor Yellow
    Write-Host "https://github.com/$Owner/$Repo/releases/new" -ForegroundColor White
}

Read-Host "Нажмите Enter для выхода"
