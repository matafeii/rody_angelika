cmake_minimum_required(VERSION 3.16)
project(AngelicaEditor VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui)

qt_standard_project_setup()

set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/AngModel.cpp
    src/AngParser.cpp
    src/UiRenderer.cpp
)

set(HEADERS
    src/MainWindow.h
    src/AngModel.h
    src/AngParser.h
    src/UiRenderer.h
)

set(UI
    src/MainWindow.ui
)

qt_add_executable(AngelicaEditor
  src/main.cpp
  src/MainWindow.cpp
  src/MainWindow.ui
  src/AngModel.cpp
  src/AngParser.cpp
  src/UiRenderer.cpp
  src/MainWindow.h
  src/AngModel.h
  src/AngParser.h
  src/UiRenderer.h
)

target_link_libraries(AngelicaEditor Qt6::Core Qt6::Widgets Qt6::Gui)

