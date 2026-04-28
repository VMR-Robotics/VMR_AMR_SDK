cmake_minimum_required(VERSION 3.1)

# 项目名称
project(vmr_sdk)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC")

# 自动检测 Ubuntu 版本
execute_process(
    COMMAND lsb_release -rs
    OUTPUT_VARIABLE UBUNTU_VERSION
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

# 自动检测架构
if(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64|ARM64")
    set(ARCH_DIR "arm64")
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64|x64")
    set(ARCH_DIR "x86")
else()
    set(ARCH_DIR "${CMAKE_SYSTEM_PROCESSOR}")
endif()

set(SDK_LIB_DIR ${CMAKE_SOURCE_DIR}/../../lib/${ARCH_DIR}/${UBUNTU_VERSION})
message(STATUS "SDK library path: ${SDK_LIB_DIR}")

include_directories(
        "../../include/"
        )

add_executable(demo demo.cpp)
target_link_libraries(demo ${SDK_LIB_DIR}/libvmr_sdk.so)

add_executable(demo_en demo_en.cpp)
target_link_libraries(demo_en ${SDK_LIB_DIR}/libvmr_sdk.so)
# 设置库的输出目录
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/output)

cmake_minimum_required(VERSION 3.16)
project(robot_grpc)

set(CMAKE_CXX_STANDARD 17)
set(PROTO_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR})
