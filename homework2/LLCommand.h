#ifndef LLCOMMAND_H
#define LLCOMMAND_H

#include <string>
#include <vector>
#include <sys/stat.h>
#include <dirent.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

class LLCommand {
public:
    LLCommand();
    ~LLCommand();
    
    // 获取单个文件的详细信息
    static std::string getFileDetails(const std::string& filePath);
    
    // 模拟 ls 命令，列出目录内容的详细信息，默认为当前目录
    static std::vector<std::string> listDirectory(const std::string& dirPath = ".");
    
private:
    // 获取文件类型字符
    static char getFileType(mode_t mode);

    // 格式化文件权限
    static std::string formatPermissions(mode_t mode);
};

#endif // LLCOMMAND_H