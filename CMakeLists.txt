cmake_minimum_required(VERSION 3.16)
project(ImageOCRApp VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ВОТ ЭТИ ТРИ СТРОКИ ОБЯЗАТЕЛЬНЫ:
set(CMAKE_AUTOMOC ON) # Автоматический запуск MOC для Q_OBJECT
set(CMAKE_AUTORCC ON) # Для ресурсов (иконки и т.д.)
set(CMAKE_AUTOUIC ON) # Для .ui файлов (если будешь использовать Designer)

# Поиск Qt6
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Поиск Tesseract и Leptonica (через PkgConfig или CMake)
find_package(PkgConfig REQUIRED)
pkg_check_modules(TESSERACT REQUIRED tesseract)
pkg_check_modules(LEPTONICA REQUIRED lept)

add_executable(ImageOCRApp
    src/main.cpp
    src/MainWindow.cpp
    src/MainWindow.hpp
    src/OCRAgent.cpp
    src/OCRAgent.hpp
)

target_link_libraries(ImageOCRApp PRIVATE 
    Qt6::Widgets 
    ${TESSERACT_LIBRARIES} 
    ${LEPTONICA_LIBRARIES}
)

target_include_directories(ImageOCRApp PRIVATE 
    ${TESSERACT_INCLUDE_DIRS} 
    ${LEPTONICA_INCLUDE_DIRS}
)