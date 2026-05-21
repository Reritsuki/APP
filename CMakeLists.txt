cmake_minimum_required(VERSION 3.10)
project(VectorDiagramTN VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Поиск GTK3
find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK3 REQUIRED gtk+-3.0)

# Исходные файлы
set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/Calculator.cpp
)

set(HEADERS
    src/MainWindow.h
    src/Calculator.h
)

# Создаем исполняемый файл
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Подключаем заголовки GTK3
target_include_directories(${PROJECT_NAME} PRIVATE ${GTK3_INCLUDE_DIRS})

# Линкуем GTK3
target_link_libraries(${PROJECT_NAME} ${GTK3_LIBRARIES})

# Опции компиляции
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Установка
install(TARGETS ${PROJECT_NAME} DESTINATION bin)

# CPack конфигурация для создания дистрибутива
set(CPACK_PACKAGE_NAME "VectorDiagramTN")
set(CPACK_PACKAGE_VENDOR "Vector Diagram TN")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Векторная диаграмма трансформатора напряжения")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_VERSION_MAJOR ${PROJECT_VERSION_MAJOR})
set(CPACK_PACKAGE_VERSION_MINOR ${PROJECT_VERSION_MINOR})
set(CPACK_PACKAGE_VERSION_PATCH ${PROJECT_VERSION_PATCH})
set(CPACK_PACKAGE_INSTALL_DIRECTORY "VectorDiagramTN")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/README.md")
set(CPACK_GENERATOR "ZIP")
set(CPACK_ARCHIVE_COMPONENT_INSTALL ON)
set(CPACK_COMPONENTS_ALL_UNSPECIFIED_REQUIRED TRUE)

include(CPack)
