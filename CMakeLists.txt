cmake_minimum_required(VERSION 3.16)
project(ProductivitySuite)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

add_executable(ProductivitySuite
    main.cpp
    Entity.cpp
    HabitLog.cpp
    Habit.cpp
    HabitStorage.cpp
    HabitController.cpp
    HabitListWidget.cpp
    MainWindow.cpp
    HabitDetailWidget.cpp
)

target_link_libraries(ProductivitySuite Qt6::Core Qt6::Widgets)