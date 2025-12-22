#ifndef BUFFERED_FILE_H
#define BUFFERED_FILE_H

#include <fcntl.h>
#include <cstdio>
#include <cstring>
#include <unistd.h>

#define BUFFER_SIZE 4096 // 缓冲区大小

class BufferedFile {
private:
    int fd;                                  // 文件描述符
    char* read_buffer;                       // 读缓冲区
    char* write_buffer;                      // 写缓冲区
    size_t read_buf_pos;                     // 读缓冲区当前位置
    size_t read_buf_size;                    // 读缓冲区已填充数据大小
    size_t write_buf_pos;                    // 写缓冲区当前位置
    off_t file_pos;                          // 文件当前位置
    bool write_buffer_dirty;                 // 写缓冲区是否需要刷新

    // 内部辅助函数刷新写缓冲区和填充读缓冲区
    int flush_write_buffer();
    int fill_read_buffer();
    
public:
    BufferedFile();
    ~BufferedFile();
    
    // 文件操作接口
    int open(const char* pathname, int flags, mode_t mode = 0);
    ssize_t read(void* buf, size_t count);
    ssize_t write(const void* buf, size_t count);
    off_t lseek(off_t offset, int whence);
    int close();
};

#endif // BUFFERED_FILE_H