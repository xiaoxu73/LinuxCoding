# BufferedFile - 带缓存的文件操作类

BufferedFile 是一个 C++ 实现的带缓存文件操作类，它封装了 POSIX 文件操作接口 (open, read, write, lseek, close)，并通过内部缓冲机制减少系统调用次数，从而提高文件 I/O 性能。

## 功能特性

- 封装标准 POSIX 文件操作接口
- 双缓冲区设计（读缓冲区和写缓冲区分离）
- 智能缓冲策略，根据数据量自动选择最优路径
- 减少系统调用次数，提高小数据量频繁读写性能
- 符合 POSIX 标准的错误处理机制
- RAII 资源管理，确保文件正确关闭

## 性能优势

BufferedFile 在处理小数据量频繁读写时具有显著性能优势。通过内部测试，在100万次单字节写入操作中，相比原生 write 系统调用，性能提升可达10倍以上。

## 项目结构

```
.
├── BufferedFile.h          # 类声明文件
├── BufferedFile.cpp        # 类实现文件
├── test_buffered_file.cpp  # Google Test 测试文件
├── CMakeLists.txt          # CMake 构建配置文件
├── README.md               # 项目说明文档
└── LICENSE                 # 许可证文件
```

## 构建与运行

### 环境要求

- CMake 3.22 或更高版本
- 支持 C++11 的编译器 (GCC/Clang)
- Git (用于获取 Google Test)

### 构建步骤

```bash
# 创建构建目录
mkdir build && cd build

# 生成构建系统
cmake ..

# 编译项目
cmake --build .

# 或者使用 make
# make
```

### 运行测试

```bash
# 在 build 目录下运行测试
./bin/test_buffered_file

# 或者使用 CTest 运行所有测试
ctest
```

## 使用示例

```cpp
#include "BufferedFile.h"

int main() {
    BufferedFile file;
    
    // 打开文件
    if (file.open("test.txt", O_RDWR | O_CREAT, 0644) == 0) {
        // 写入数据
        const char* data = "Hello, World!";
        file.write((void*)data, strlen(data));
        
        // 重新定位到文件开始
        file.lseek(0, SEEK_SET);
        
        // 读取数据
        char buffer[100];
        ssize_t bytesRead = file.read(buffer, sizeof(buffer) - 1);
        if (bytesRead > 0) {
            buffer[bytesRead] = '\0';
            printf("读取到的数据: %s\n", buffer);
        }
        
        // 关闭文件
        file.close();
    }
    
    return 0;
}
```

## 缓冲策略

BufferedFile 采用了多种优化策略来提高性能：

1. **双缓冲分离**：读写操作使用独立的缓冲区，避免相互干扰
2. **智能数据路由**：
   - 小数据量操作使用缓冲区减少系统调用
   - 大数据量操作(≥BUFFER_SIZE)直接读写，避免额外内存拷贝
3. **写缓冲优化**：
   - 写缓冲区满时自动刷新
   - 大量写入时(>2×BUFFER_SIZE)直接写入文件，避免缓冲区抖动
4. **位置同步**：维护逻辑文件指针，确保 seek、read、write 操作的语义正确性

## 测试覆盖

项目使用 Google Test 框架进行全面测试，包括：

- 基本功能测试 (open/close, read/write)
- 边界条件测试 (0字节读写, 缓冲区边界)
- 错误处理测试 (未打开文件操作等)
- 大数据量读写测试 (10MB数据)
- 性能对比测试

## 许可证

本项目采用 MIT 许可证，详见 [LICENSE](LICENSE) 文件。