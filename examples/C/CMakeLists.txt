cmake_minimum_required(VERSION 3.1)

add_executable(demo demo.c)

# 2. 设置 C 标准 (C99)
set_target_properties(demo PROPERTIES C_STANDARD 99)

# 3. 设置头文件路径 (复用之前的 ../include)
target_include_directories(demo PRIVATE ../../include/)

# 4. 链接库
# 注意：必须显式链接 stdc++、m (数学库)、pthread (线程库)
target_link_libraries(demo
    ${CMAKE_SOURCE_DIR}/../../lib/arm64/libvmr_sdk.so
    stdc++
    pthread
)