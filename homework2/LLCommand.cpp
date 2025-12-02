#include "LLCommand.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <unistd.h>
#include <cstring>

std::string LLCommand::getFileDetails(const std::string& filePath) {
    struct stat fileStat;
    
    if (stat(filePath.c_str(), &fileStat) == -1) {
        return "Cannot access '" + filePath + "': No such file or directory";
    }
    
    std::stringstream ss;
    
    // 文件类型和权限
    ss << formatPermissions(fileStat.st_mode) << " ";
    
    // 硬链接数
    ss << std::setw(3) << fileStat.st_nlink << " ";
    
    // 所有者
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
    
    // 文件大小
    ss << std::right << std::setw(8) << formatFileSize(fileStat.st_size) << " ";
    
    // 修改时间
    ss << formatTime(fileStat.st_mtime) << " ";
    
    // 文件名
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
    
    if ((dir = opendir(dirPath.c_str())) != NULL) {
        while ((ent = readdir(dir)) != NULL) {
            // 跳过当前目录和父目录
            if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) {
                continue;
            }
            
            std::string fullPath;
            if (dirPath == ".") {
                fullPath = ent->d_name;
            } else {
                fullPath = dirPath + "/" + ent->d_name;
            }
            
            result.push_back(getFileDetails(fullPath));
        }
        closedir(dir);
        
        // 排序结果
        std::sort(result.begin(), result.end());
    } else {
        result.push_back("Cannot access '" + dirPath + "': No such file or directory");
    }
    
    return result;
}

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

std::string LLCommand::formatFileSize(off_t size) {
    std::stringstream ss;
    ss << size;
    return ss.str();
}

std::string LLCommand::formatTime(time_t time) {
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%b %d %H:%M", localtime(&time));
    return std::string(buffer);
}