cmake_minimum_required(VERSION 3.16)
project(simulation_capteurs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)

set(QT_PACKAGE Qt6)
find_package(Qt6 COMPONENTS Widgets QUIET)
if(NOT Qt6_FOUND)
    message(STATUS "Qt6 non trouve, tentative avec Qt5")
    set(QT_PACKAGE Qt5)
    find_package(Qt5 REQUIRED COMPONENTS Widgets)
endif()

file(GLOB SIMCORE_SOURCES
    src/args.cpp
    src/scheduler.cpp
    src/sensor.cpp
    src/server.cpp
    src/simulation.cpp
    src/statistics.cpp
)

add_library(simcore ${SIMCORE_SOURCES})
target_include_directories(simcore PUBLIC src)
target_link_libraries(simcore PUBLIC pthread)

add_executable(simulation_cli src/main.cpp)
target_link_libraries(simulation_cli PRIVATE simcore)

add_executable(simui
    src/ui/main.cpp
    src/ui/MainWindow.cpp
    src/ui/MainWindow.hpp
    src/ui/SimulationRunner.cpp
    src/ui/SimulationRunner.hpp
)
target_link_libraries(simui PRIVATE simcore ${QT_PACKAGE}::Widgets)

add_executable(simui2
    src/ui/main2.cpp
    src/ui/MainWindow2.cpp
    src/ui/MainWindow2.hpp
    src/ui/SimulationRunner.cpp
    src/ui/SimulationRunner.hpp
    src/ui/SensorItem.cpp
    src/ui/SensorItem.hpp
    src/ui/ServerItem.cpp
    src/ui/ServerItem.hpp
    src/ui/LinkItem.cpp
    src/ui/LinkItem.hpp
)
target_link_libraries(simui2 PRIVATE simcore ${QT_PACKAGE}::Widgets)
