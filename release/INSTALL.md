# VectorDiagramTN - Установка

## Вариант 1: Портативная версия (рекомендуется)

1. Распакуйте `VectorDiagramTN_Portable_1.0.0.zip` в любую папку
2. Запустите `init.bat` (настраивает окружение и запускает приложение)
3. Готово!

## Вариант 2: EXE установщик

### Требования
- [Inno Setup](https://jrsoftware.org/isdl.php) (скачайте и установите)

### Создание установщика
1. Откройте терминал в папке проекта
2. Запустите: `create_installer.bat`
3. Установщик будет создан в `build\installer_output\`

## Вариант 3: Сборка из исходников

### Требования
- CMake 3.10+
- Ninja
- GTK3 (в MSYS2: `pacman -S mingw-w64-x86_64-gtk3`)
- GCC/MinGW64

### Сборка
```bash
mkdir build && cd build
cmake .. -G Ninja
ninja
```

## Системные требования
- Windows 7 или новее
- 64-разрядная система
- 50 МБ свободного места

## Поддержка
При возникновении проблем проверьте:
1. Все DLL файлы присутствуют в папке `bin`
2. Запущен антивирус (может блокировать DLL)
3. Установлены последние обновления Windows

## Структура портативной версии
```
VectorDiagramTN_Portable_1.0.0/
├── bin/
│   ├── VectorDiagramTN.exe    # Исполняемый файл
│   ├── *.dll                   # 44 DLL зависимостей
│   └── gdk-pixbuf-query-loaders.exe
├── lib/
│   └── gdk-pixbuf-2.0/2.10.0/
│       ├── loaders.cache       # Кэш загрузчиков изображений
│       └── loaders/            # 15 DLL загрузчиков (PNG, JPEG, etc.)
├── share/
│   └── themes/                 # Темы GTK
├── init.bat                    # Скрипт инициализации
├── README.md                   # Документация
└── INSTALL.md                  # Этот файл
```
