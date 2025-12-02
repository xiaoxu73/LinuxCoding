cmake_minimum_required(VERSION 3.22)
cmake_policy(SET CMP0135 NEW)  # 修复时间戳警告

project(homework1)

# 不要在这里设置 CMAKE_C_COMPILER / CMAKE_CXX_COMPILER，会报错

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 11)

# 设置可执行文件输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# 启用测试
enable_testing()

# 包含FetchContent模块
include(FetchContent)

# 获取Google Test
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.14.0
)

# 设置Google Test选项
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

include_directories(.)

# 源文件
file(GLOB SRCS BufferedFile.cpp)

# 测试可执行文件
add_executable(test_buffered_file test_buffered_file.cpp ${SRCS})
target_link_libraries(test_buffered_file GTest::gtest_main)

# 添加测试
add_test(NAME test_buffered_file COMMAND test_buffered_file)