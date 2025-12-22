#include "BufferedFile.h"
#include <gtest/gtest.h>
#include <cstring>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <cstdlib>

class BufferedFileTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 创建临时文件用于测试
        strcpy(temp_filename, "/tmp/buffered_file_test");
        mkstemp(temp_filename);
    }

    void TearDown() override {
        // 测试结束后删除临时文件
        unlink(temp_filename);
    }

    char temp_filename[256];
};

// 测试正常打开和关闭文件
TEST_F(BufferedFileTest, OpenCloseFile) {
    BufferedFile bf;
    ASSERT_EQ(bf.open(temp_filename, O_RDWR | O_CREAT, 0644), 0);
    ASSERT_EQ(bf.close(), 0);
}

// 测试写入功能
TEST_F(BufferedFileTest, WriteToFile) {
    BufferedFile bf;
    ASSERT_EQ(bf.open(temp_filename, O_RDWR | O_CREAT, 0644), 0);
    
    const char* test_data = "Hello, World!";
    ssize_t written = bf.write((void*)test_data, strlen(test_data));
    ASSERT_EQ(written, strlen(test_data));
    
    ASSERT_EQ(bf.close(), 0);
}

// 测试读取功能
TEST_F(BufferedFileTest, ReadFromFile) {
    BufferedFile bf;
    ASSERT_EQ(bf.open(temp_filename, O_RDWR | O_CREAT, 0644), 0);
    
    const char* test_data = "Hello, World!";
    ssize_t written = bf.write((void*)test_data, strlen(test_data));
    ASSERT_EQ(written, strlen(test_data));
    
    ASSERT_EQ(bf.close(), 0);
    
    // 重新打开文件进行读取测试
    ASSERT_EQ(bf.open(temp_filename, O_RDONLY), 0);
    
    char buffer[100];
    ssize_t read_bytes = bf.read(buffer, sizeof(buffer) - 1);
    ASSERT_EQ(read_bytes, strlen(test_data));
    buffer[read_bytes] = '\0';
    
    ASSERT_STREQ(buffer, test_data);
    ASSERT_EQ(bf.close(), 0);
}

// 测试lseek功能
TEST_F(BufferedFileTest, SeekInFile) {
    BufferedFile bf;
    ASSERT_EQ(bf.open(temp_filename, O_RDWR | O_CREAT, 0644), 0);
    
    const char* test_data = "Hello, World!";
    bf.write((void*)test_data, strlen(test_data));
    
    // 移动到文件开始位置
    ASSERT_EQ(bf.lseek(0, SEEK_SET), 0);
    
    char buffer[100];
    ssize_t read_bytes = bf.read(buffer, sizeof(buffer) - 1);
    ASSERT_EQ(read_bytes, strlen(test_data));
    buffer[read_bytes] = '\0';
    
    ASSERT_STREQ(buffer, test_data);
    ASSERT_EQ(bf.close(), 0);
}

// 测试大量数据读写
TEST_F(BufferedFileTest, LargeDataReadWrite) {
    BufferedFile bf;
    ASSERT_EQ(bf.open(temp_filename, O_RDWR | O_CREAT, 0644), 0);
    
    // 创建较大数据进行测试
    const size_t large_data_size = 10 * 1024 * 1024; // 10 MB
    char* large_data = new char[large_data_size];
    
    // 填充数据
    for (size_t i = 0; i < large_data_size; ++i) {
        large_data[i] = 'A' + (i % 26);
    }
    
    // 写入大数据
    ssize_t written = bf.write(large_data, large_data_size);
    ASSERT_EQ(written, large_data_size);
    
    ASSERT_EQ(bf.close(), 0);
    
    // 重新打开并读取验证
    ASSERT_EQ(bf.open(temp_filename, O_RDONLY), 0);
    
    char* read_buffer = new char[large_data_size];
    ssize_t read_bytes = bf.read(read_buffer, large_data_size);
    ASSERT_EQ(read_bytes, large_data_size);
    
    // 验证数据一致性
    ASSERT_EQ(memcmp(large_data, read_buffer, large_data_size), 0);
    
    delete[] large_data;
    delete[] read_buffer;
    
    ASSERT_EQ(bf.close(), 0);
}

// 测试构造和析构函数
TEST_F(BufferedFileTest, ConstructorAndDestructor) {
    BufferedFile* bf = new BufferedFile();
    delete bf; // 应该能正常析构
    
    // 不做任何操作也应该正常工作
    BufferedFile bf2;
}

// 测试错误处理
TEST_F(BufferedFileTest, ErrorHandling) {
    BufferedFile bf;
    
    // 在未打开文件的情况下尝试读取应该失败
    char buffer[10];
    ASSERT_EQ(bf.read(buffer, sizeof(buffer)), -1);
    
    // 在未打开文件的情况下尝试写入应该失败
    ASSERT_EQ(bf.write(buffer, sizeof(buffer)), -1);
    
    // 在未打开文件的情况下尝试seek应该失败
    ASSERT_EQ(bf.lseek(0, SEEK_SET), -1);
    
    // 在未打开文件的情况下尝试关闭应该失败
    ASSERT_EQ(bf.close(), -1);
}

// 测试边界条件
TEST_F(BufferedFileTest, BoundaryConditions) {
    BufferedFile bf;
    ASSERT_EQ(bf.open(temp_filename, O_RDWR | O_CREAT, 0644), 0);
    
    // 测试0字节读写
    ASSERT_EQ(bf.read(nullptr, 0), -1);
    ASSERT_EQ(bf.write(nullptr, 0), -1);
    
    // 测试单字节操作
    char c = 'A';
    ASSERT_EQ(bf.write(&c, 1), 1);
    
    // 测试缓冲区边界
    char buffer[BUFFER_SIZE + 10];
    ASSERT_EQ(bf.write(buffer, BUFFER_SIZE), BUFFER_SIZE);
    
    ASSERT_EQ(bf.close(), 0);
}

// 测试性能
TEST_F(BufferedFileTest, PerformanceComparison) {
    const int iterations = 1000000;
    const char data = 'A';
    
    // 原生write性能测试
    auto start_native = std::chrono::high_resolution_clock::now();
    int fd = open(temp_filename, O_RDWR | O_CREAT, 0644);
    for (int i = 0; i < iterations; ++i) {
        write(fd, &data, 1);
    }
    close(fd);
    auto end_native = std::chrono::high_resolution_clock::now();
    
    // 缓冲实现性能测试
    BufferedFile bf;
    bf.open(temp_filename, O_RDWR | O_CREAT, 0644);
    auto start_buffered = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        bf.write(&data, 1);
    }
    bf.close();
    auto end_buffered = std::chrono::high_resolution_clock::now();
    
    // 计算性能提升
    auto native_time = std::chrono::duration_cast<std::chrono::microseconds>(end_native - start_native).count();
    auto buffered_time = std::chrono::duration_cast<std::chrono::microseconds>(end_buffered - start_buffered).count();
    
    std::cout << "Native write time: " << native_time << " μs" << std::endl;
    std::cout << "Buffered write time: " << buffered_time << " μs" << std::endl;
    std::cout << "Performance improvement: " << (double)native_time/buffered_time << "x" << std::endl;
    
    // 验证性能提升显著
    ASSERT_LT(buffered_time, native_time / 10); // 应该有至少10倍提升
}