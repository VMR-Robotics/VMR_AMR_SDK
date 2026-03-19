cmake_minimum_required(VERSION 3.1)

# 项目名称
project(vmr_sdk)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC")
include_directories(
        "../../include/"
        )

add_executable(demo demo.cpp)
target_link_libraries(demo ${CMAKE_SOURCE_DIR}/../../lib/arm64/22.04/libvmr_sdk.so)

add_executable(demo_en demo_en.cpp)
target_link_libraries(demo_en ${CMAKE_SOURCE_DIR}/../../lib/arm64/22.04/libvmr_sdk.so)
# 设置库的输出目录
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/output)

cmake_minimum_required(VERSION 3.16)
project(robot_grpc)

set(CMAKE_CXX_STANDARD 17)
set(PROTO_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR})
