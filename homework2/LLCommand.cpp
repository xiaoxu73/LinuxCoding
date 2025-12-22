#include "LLCommand.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <unistd.h>
#include <cstring>

LLCommand::LLCommand() {
}

LLCommand::~LLCommand() {
}

std::string LLCommand::getFileDetails(const std::string& filePath) {
    struct stat fileStat; // 用于存储文件状态信息
    
    // 获取文件状态信息，使用 lstat 以处理符号链接
    if (lstat(filePath.c_str(), &fileStat) == -1) {
        return "无法访问" + filePath + "': 没有此文件或目录";
    }
    
    std::stringstream ss;  // 创建一个字符串流，用于格式化输出
    
    // 文件类型和权限
    ss << formatPermissions(fileStat.st_mode) << " ";
    
    // 硬链接数，setw设置流最小输出宽度
    ss << std::setw(3) << fileStat.st_nlink << " ";
    
    // 所有者，最小输出宽度8并且左对齐
    struct passwd *pw = getpwuid(fileStat.st_uid);
    if (pw) {
        ss << std::left << std::setw(8) << pw->pw_name << " ";
    } else {
        ss << std::left << std::setw(8) << fileStat.st_uid << " ";
    }
    
    // 组
    struct group *gr = getgrgid(fileStat.st_gid);
    if (gr) {
        ss << std::left << std::setw(8) << gr->gr_name << " ";
    } else {
        ss << std::left << std::setw(8) << fileStat.st_gid << " ";
    }
    
    // 文件大小，最小输出宽度8并且右对齐
    ss << std::right << std::setw(8) << std::to_string(fileStat.st_size) << " ";
    
    // 修改时间
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%b %d %H:%M", localtime(&fileStat.st_mtime));
    ss << std::string(buffer) << " ";
    
    // 文件名，如果路径中找到了斜杠，则只提取文件名部分
    size_t pos = filePath.find_last_of('/');
    if (pos != std::string::npos) {
        ss << filePath.substr(pos + 1);
    } else {
        ss << filePath;
    }
    
    return ss.str();
}

std::vector<std::string> LLCommand::listDirectory(const std::string& dirPath) {
    std::vector<std::string> result;
    DIR *dir;
    struct dirent *ent;
    
    // 打开目录，读取目录项，并添加格式化目录项元信息到result向量中
    if ((dir = opendir(dirPath.c_str())) != NULL) {
        while ((ent = readdir(dir)) != NULL) {
            // 跳过当前目录和父目录
            if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) {
                continue;
            }
            
            std::string fullPath = dirPath + "/" + ent->d_name;
            result.push_back(getFileDetails(fullPath));
        }
        closedir(dir);
        
        // 排序结果
        std::sort(result.begin(), result.end());
    } else {
        result.push_back("无法访问" + dirPath + "': 没有此文件或目录");
    }
    
    return result;
}

// 获取文件类型和权限字段后，返回格式化字符串
std::string LLCommand::formatPermissions(mode_t mode) {
    std::string perms(10, '-');
    
    // 文件类型
    perms[0] = getFileType(mode);
    
    // 所有者权限
    if (mode & S_IRUSR) perms[1] = 'r';
    if (mode & S_IWUSR) perms[2] = 'w';
    if (mode & S_IXUSR) perms[3] = 'x';
    
    // 组权限
    if (mode & S_IRGRP) perms[4] = 'r';
    if (mode & S_IWGRP) perms[5] = 'w';
    if (mode & S_IXGRP) perms[6] = 'x';
    
    // 其他用户权限
    if (mode & S_IROTH) perms[7] = 'r';
    if (mode & S_IWOTH) perms[8] = 'w';
    if (mode & S_IXOTH) perms[9] = 'x';
    
    return perms;
}

// 获取文件类型，返回格式化字符
char LLCommand::getFileType(mode_t mode) {
    if (S_ISREG(mode)) return '-';
    if (S_ISDIR(mode)) return 'd';
    if (S_ISLNK(mode)) return 'l';
    if (S_ISCHR(mode)) return 'c';
    if (S_ISBLK(mode)) return 'b';
    if (S_ISFIFO(mode)) return 'p';
    if (S_ISSOCK(mode)) return 's';
    return '?';
}

