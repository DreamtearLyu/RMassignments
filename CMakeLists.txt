cmake_minimum_required(VERSION 3.10)
project(MyTasks LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

# 任务1：一个独立程序
add_executable(task1 task1.cpp)
target_include_directories(task1 PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(task1 PRIVATE ${OpenCV_LIBS})

# 任务2：另一个独立程序
add_executable(task2 task2.cpp)
target_include_directories(task2 PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(task2 PRIVATE ${OpenCV_LIBS})