#include "LLCommand.h"
#include <gtest/gtest.h>
#include <fstream>
#include <iostream>

TEST(LLCommandTest, FileDetails) {
    // 创建临时文件
    std::ofstream temp("test_file.tmp");
    temp << "test";
    temp.close();

    std::cout << "Testing LLCommand - File details:\n";
    std::cout << LLCommand::getFileDetails("test_file.tmp") << "\n";
    
    remove("test_file.tmp");
}

TEST(LLCommandTest, DirectoryListing) {
    std::cout << "Testing LLCommand - Directory listing:\n";
    std::vector<std::string> files = LLCommand::listDirectory(".");
    for (const auto& file : files) {
        std::cout << file << "\n";
    }
}