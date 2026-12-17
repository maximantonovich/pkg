cmake_minimum_required(VERSION 3.16)
project(LetterA3D VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS
    Core Gui Widgets OpenGL OpenGLWidgets
)
find_package(OpenGL REQUIRED)

add_executable(LetterA3D
    main.cpp
    mainwindow.cpp
    widget.cpp
    mainwindow.h
    widget.h
)

target_link_libraries(LetterA3D PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
    OpenGL::GL
)

if(WIN32)
    set_target_properties(LetterA3D PROPERTIES WIN32_EXECUTABLE TRUE)
endif()