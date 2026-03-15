cmake_minimum_required(VERSION 3.10)
project(QraftLauncher LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/Bin)

find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets)

qt5_add_resources(RESOURCE_SOURCES
    Resources/Images.qrc
    Resources/Fonts.qrc
)

add_executable(${PROJECT_NAME}
    Source/Main.cpp
    Source/ScalePixmap.hpp
    # Source/GetAvatarFromSkin.hpp
    Source/UI/MainWindow.ui
    Source/UI/MainWindow.cpp
    Source/UI/MainWindow.hpp
    Source/UI/WindowButtons.cpp
    Source/UI/WindowButtons.hpp
    Source/UI/UserInfoWidget.cpp
    Source/UI/UserInfoWidget.hpp

    ${RESOURCE_SOURCES}
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${Qt5_DIR_ROOT}/include
    Include
    Source
    Source/UI
)
target_link_libraries(${PROJECT_NAME} PRIVATE Qt5::Core Qt5::Gui Qt5::Widgets)

target_sources(${PROJECT_NAME} PRIVATE ${RESOURCE_SOURCES})
