cmake_minimum_required(VERSION 3.10)
project(QraftLauncher LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(Qt5_DIR "C:/App/Qt/5.15.2/mingw81_64/lib/cmake/Qt5")
set(Qt5_DIR_ROOT "C:/App/Qt/5.15.2/mingw81_64")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/Bin)

find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets)

qt5_add_resources(QraftLauncher_Resources Resources.qrc)

add_executable(${PROJECT_NAME}
    Main.cpp
    Source/Launcher.cpp
    Source/Launcher.hpp
    Source/ScaleImage.hpp
    Source/Launch.hpp
    Source/GetAvatarFromSkin.hpp
    Source/UI/WindowButtons.cpp
    Source/UI/WindowButtons.hpp
    Source/UI/UserInfoWidget.cpp
    Source/UI/UserInfoWidget.hpp

    Resources/Images.qrc
    Resources/Fonts.qrc
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${Qt5_DIR_ROOT}/include
    Include
    Source
    Source/UI
)
target_link_libraries(${PROJECT_NAME} PRIVATE Qt5::Core Qt5::Gui Qt5::Widgets)

target_sources(${PROJECT_NAME} PRIVATE ${QraftLauncher_Resources})
