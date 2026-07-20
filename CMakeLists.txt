cmake_minimum_required(VERSION 3.14)
project(trace_system)

# C++17标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 头文件目录
include_directories(./include)

# 关键：必须写全两个cpp源码，空格分隔
add_executable(demo
    main.cpp
    src/logger.cpp
    src/thread_pool.cpp
)

# 可执行文件输出到bin文件夹
set_target_properties(demo PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin
)