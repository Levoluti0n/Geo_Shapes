cmake_minimum_required(VERSION 3.22)
project(GShapes VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

option(GSHAPES_BUILD_TESTS "Build unit tests" ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(Warnings)

find_package(Qt5 5.15 REQUIRED COMPONENTS Widgets)

add_library(GShapesCore
    src/core/CommandContext.cpp
    src/core/CommandExecutor.cpp
    src/core/CommandParser.cpp
    src/core/ShapeModel.cpp
    src/core/ShapeRepository.cpp
    src/core/commands/ConnectCommand.cpp
    src/core/commands/CreateLineCommand.cpp
    src/core/commands/CreateRectangleCommand.cpp
    src/core/commands/CreateSquareCommand.cpp
    src/core/commands/CreateTriangleCommand.cpp
    src/core/commands/ExecuteFileCommand.cpp
    src/io/FileCommandReader.cpp
)
target_include_directories(GShapesCore
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)
setup_warnings(GShapesCore)

add_executable(GShapes
    src/main.cpp
    src/ui/CanvasWidget.cpp
    src/ui/CommandConsoleWidget.cpp
    src/ui/LogWidget.cpp
    src/ui/MainWindow.cpp
    src/ui/UiCoordinator.cpp
    resources/resources.qrc
)
target_include_directories(GShapes
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_link_libraries(GShapes PRIVATE GShapesCore Qt5::Widgets)
setup_warnings(GShapes)
set_target_properties(GShapes PROPERTIES WIN32_EXECUTABLE TRUE MACOSX_BUNDLE TRUE)

if(GSHAPES_BUILD_TESTS)
    include(FetchContent)
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_executable(GShapesTests
        tests/core/ShapeRepositoryTests.cpp
        tests/io/FileCommandReaderTests.cpp
    )
    target_link_libraries(GShapesTests PRIVATE GShapesCore GTest::gtest_main)
    setup_warnings(GShapesTests)
    add_test(NAME GShapesCoreTests COMMAND GShapesTests)
endif()

