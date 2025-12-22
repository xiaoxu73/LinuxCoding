# LLCommand - Linux ls 命令模拟器

[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

LLCommand 是一个用 C++ 实现的命令行工具库，模拟了 Linux 系统中的 `ls -l` 命令功能。它可以获取文件和目录的详细信息，包括权限、所有者、大小、修改时间等。

## 功能特点

- 获取单个文件的详细信息（类似于 `ls -l filename`）
- 列出目录中所有文件的详细信息（类似于 `ls -l directory/`）
- 显示文件类型和权限（读/写/执行）
- 显示文件所有者和所属组
- 显示文件大小和最后修改时间
- 支持符号链接、设备文件等特殊文件类型识别

## 编译和安装

### 环境要求

- C++17 编译器（如 GCC 7+ 或 Clang 5+）
- CMake 3.22 或更高版本
- Git（用于获取 Google Test 依赖）

### 构建步骤

```bash
# 克隆项目
git clone <repository-url>
cd homework2

# 创建构建目录
mkdir build && cd build

# 配置项目
cmake ..

# 编译项目
make
```

编译后的测试可执行文件位于 `build/bin/test_command`。

## 运行测试

项目使用 Google Test 框架进行单元测试：

```bash
# 在 build 目录中运行测试
./bin/test_command
```

或者使用 CTest：

```bash
ctest
```

## 使用示例

```cpp
#include "LLCommand.h"

// 获取单个文件详细信息
std::string fileInfo = LLCommand::getFileDetails("example.txt");
std::cout << fileInfo << std::endl;

// 列出当前目录所有文件
std::vector<std::string> files = LLCommand::listDirectory(".");
for (const auto& file : files) {
    std::cout << file << std::endl;
}
```

## API 说明

### getFileDetails(const std::string& filePath)

获取指定文件的详细信息。

参数：
- `filePath`: 文件路径

返回值：
- 包含文件详细信息的字符串，格式类似于 `ls -l` 命令输出

### listDirectory(const std::string& dirPath = ".")

列出指定目录中的文件详细信息。

参数：
- `dirPath`: 目录路径，默认为当前目录

返回值：
- 包含目录中各文件详细信息的字符串向量

## 许可证

本项目采用 MIT 许可证，详情请参见 [LICENSE](LICENSE) 文件。