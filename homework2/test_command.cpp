#include "LLCommand.h"
#include <gtest/gtest.h>
#include <fstream>
#include <iostream>

// 测试获取文件元信息
TEST(LLCommandTest, FileDetails) {
    // 创建临时文件
    std::ofstream temp("test_file.tmp");
    temp << "test";
    temp.close();

    std::cout << "测试获取文件元信息:\n";
    std::cout << LLCommand::getFileDetails("test_file.tmp") << "\n";
    
    remove("test_file.tmp");
}

// 测试文件权限
TEST(LLCommandTest, Permissions) {
    // 创建测试文件
    std::ofstream temp("perm.tmp");
    temp << "test";
    temp.close();
    
    // 测试不同权限
    chmod("perm.tmp", 0755);
    std::string perm755 = LLCommand::getFileDetails("perm.tmp");
    
    chmod("perm.tmp", 0644);
    std::string perm644 = LLCommand::getFileDetails("perm.tmp");
    
    // 验证权限字符串
    EXPECT_TRUE(perm755.find("-rwxr-xr-x") != std::string::npos);
    EXPECT_TRUE(perm644.find("-rw-r--r--") != std::string::npos);
    
    remove("perm.tmp");
}

// 测试输出目录列表元信息，模拟 ls 命令
TEST(LLCommandTest, DirectoryListing) {
    std::cout << "测试模拟ls -l命令:\n";
    std::vector<std::string> files = LLCommand::listDirectory(".");
    for (const auto& file : files) {
        std::cout << file << "\n";
    }
}