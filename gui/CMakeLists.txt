cmake_minimum_required(VERSION 3.16)

project(ResourceWatchGUI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Charts)

qt_standard_project_setup()

qt_add_executable(ResourceWatchGUI
    main.cpp
    ../src/cpu_monitor.cpp
    ../src/memory_monitor.cpp
    ../src/disk_monitor.cpp
    ../src/process_monitor.cpp
    ../src/load_monitor.cpp
    ../src/bottleneck_detector.cpp
    ../src/logger.cpp
    ../src/report_generator.cpp
    ../src/snapshot.cpp
)

target_include_directories(ResourceWatchGUI PRIVATE
    ../include
)

target_link_libraries(ResourceWatchGUI PRIVATE
    Qt6::Widgets
    Qt6::Charts
)
