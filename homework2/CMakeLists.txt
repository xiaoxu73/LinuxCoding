cmake_minimum_required(VERSION 3.22)
cmake_policy(SET CMP0135 NEW)  # 修复时间戳警告

project(homework2)

# 设置C++标准为17（Google Test推荐）
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置C标准
set(CMAKE_C_STANDARD 99)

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

# 对Windows友好：使用共享CRT
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

include_directories(.)
file(GLOB SRCS LLCommand.cpp)

# 添加可执行文件
add_executable(test_command 
    test_command.cpp
    ${SRCS}
)

# 链接所需的库
target_link_libraries(test_command GTest::gtest_main)

# 添加测试
add_test(NAME test_command COMMAND test_command)