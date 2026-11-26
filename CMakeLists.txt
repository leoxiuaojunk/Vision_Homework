cmake_minimum_required(VERSION 3.10)
project(Vision_Homework1)

set(CMAKE_CXX_STANDARD 17)

# 寻找 OpenCV 库
find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})

# 生成可执行文件
add_executable(Vision_Homework1 main.cpp)

# 链接 OpenCV 库
target_link_libraries(Vision_Homework1 ${OpenCV_LIBS})