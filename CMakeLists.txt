cmake_minimum_required(VERSION 3.21)

project(LaporSekolah LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS
    Core
    Widgets
    Sql
)

qt_standard_project_setup()

qt_add_executable(LaporSekolah
    main.cpp
    mainwindow.h
    mainwindow.cpp
)

target_link_libraries(LaporSekolah PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Sql
)