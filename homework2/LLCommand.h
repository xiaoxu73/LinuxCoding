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
    // 获取单个文件的详细信息
    static std::string getFileDetails(const std::string& filePath);
    
    // 列出目录内容的详细信息
    static std::vector<std::string> listDirectory(const std::string& dirPath = ".");
    
    // 格式化文件权限
    static std::string formatPermissions(mode_t mode);
    
    // 格式化文件大小
    static std::string formatFileSize(off_t size);
    
    // 格式化时间
    static std::string formatTime(time_t time);
    
private:
    // 获取文件类型字符
    static char getFileType(mode_t mode);
};

#endif // LLCOMMAND_H