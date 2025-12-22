#include "BufferedFile.h"
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <cerrno>
#include <cstdlib>
#include <algorithm>
#include <cstring>

BufferedFile::BufferedFile()
    : fd(-1), read_buffer(nullptr), write_buffer(nullptr),read_buf_size(0), read_buf_pos(0), write_buf_pos(0), file_pos(0), write_buffer_dirty(false)
{
}

BufferedFile::~BufferedFile()
{
    if (fd >= 0)
    {
        close();
    }

    if (read_buffer)
    {
        free(read_buffer);
    }

    if (write_buffer)
    {
        free(write_buffer);
    }
}

int BufferedFile::open(const char *pathname, int flags, mode_t mode)
{
    // 如果文件已打开，先关闭
    if (fd >= 0) {
        close();
    }

    // 打开文件
    fd = ::open(pathname, flags, mode);
    if (fd < 0) {
        return -1;
    }

    // 分配读缓冲区内存
    if (!read_buffer) {
        read_buffer = (char *)malloc(BUFFER_SIZE);
        if (!read_buffer) {
            ::close(fd);
            fd = -1;
            return -1;
        }
    }

    // 分配写缓冲区内存
    if (!write_buffer) {
        write_buffer = (char *)malloc(BUFFER_SIZE);
        if (!write_buffer) {
            ::close(fd);
            fd = -1;
            return -1;
        }
    }

    // 初始化缓冲区状态
    read_buf_pos = 0;
    write_buf_pos = 0;
    file_pos = 0;
    write_buffer_dirty = false;

    return 0;
}

ssize_t BufferedFile::read(void *buf, size_t count)
{
    // 参数检查
    if (fd < 0 || !buf || count == 0)
    {
        errno = EINVAL;
        return -1;
    }

    char *user_buf = static_cast<char *>(buf);
    size_t total_read = 0;

    // 循环读取数据直到全部读取
    while (total_read < count)
    {
        // 如果读缓冲区有数据，先从缓冲区读取
        if (read_buf_pos < read_buf_size)
        {
            size_t available = read_buf_size - read_buf_pos;
            size_t to_read = std::min(count - total_read, available);

            // 从缓冲区复制数据并更新位置
            memcpy(user_buf + total_read, read_buffer + read_buf_pos, to_read);
            read_buf_pos += to_read;
            total_read += to_read;
            file_pos += to_read;
        }
        else
        {
            // 缓冲区数据已读完，需要重新填充
            // 如果请求的数据量大于缓冲区大小，直接从文件读取
            size_t remaining = count - total_read;
            if (remaining >= BUFFER_SIZE)
            {
                // 直接读取文件
                ssize_t result = ::read(fd, user_buf + total_read, remaining);
                // 读取失败，返回已读取数据或错误码
                if (result <= 0)
                {
                    if (total_read > 0)
                    {
                        return total_read;
                    }
                    return result;
                }
                total_read += result;
                file_pos += result;
                break;
            }
            else
            {
                // 填充读缓冲区
                int fill_result = fill_read_buffer();
                // 填充失败或文件结束，返回已读取数据或错误码
                if (fill_result <= 0)
                {
                    if (total_read > 0)
                    {
                        return total_read;
                    }
                    return fill_result;
                }
            }
        }
    }

    return total_read;
}

ssize_t BufferedFile::write(const void *buf, size_t count)
{
    // 参数检查
    if (fd < 0 || !buf || count == 0)
    {
        errno = EINVAL;
        return -1;
    }

    const char *user_buf = static_cast<const char *>(buf);
    size_t total_written = 0;

    // 循环写入数据直到全部写入
    while (total_written < count)
    {
        // 如果写缓冲区已满，需要先刷新
        if (write_buf_pos >= BUFFER_SIZE)
        {
            if (flush_write_buffer() < 0)
            {
                if (total_written > 0)
                {
                    return total_written;
                }
                return -1;
            }
        }
        else
        {
            // 如果写入的数据量大于缓冲区剩余空间加一个缓冲区大小，直接写入文件
            if (count - total_written > 2 * BUFFER_SIZE - write_buf_pos)
            {
                // 先刷新缓冲区
                if (flush_write_buffer() < 0)
                {
                    if (total_written > 0)
                    {
                        return total_written;
                    }
                    return -1;
                }
                // 直接写入文件
                ssize_t written = ::write(fd, user_buf + total_written, count - total_written);
                if (written <= 0)
                {
                    if (total_written > 0)
                    {
                        return total_written;
                    }
                    return written;
                }
                total_written += written;
                file_pos += written;
                break;
            }
            else
            {
                // 计算可以写入缓冲区的数据量
                size_t available = BUFFER_SIZE - write_buf_pos;
                size_t to_write = std::min(count - total_written, available);

                // 将数据复制到写缓冲区，并更新位置
                memcpy(write_buffer + write_buf_pos, user_buf + total_written, to_write);
                write_buf_pos += to_write;
                total_written += to_write;
                file_pos += to_write;
                write_buffer_dirty = true;
            }
        }
    }

    return total_written;
}

off_t BufferedFile::lseek(off_t offset, int whence)
{
    if (fd < 0)
    {
        errno = EBADF;
        return -1;
    }

    // 如果写缓冲区有数据，需要先刷新
    if (write_buffer_dirty && flush_write_buffer() < 0)
    {
        return -1;
    }

    // 清空读缓冲区状态
    read_buf_size = 0;
    read_buf_pos = 0;

    // 移动文件指针
    off_t result = ::lseek(fd, offset, whence);
    if (result != -1)
    {
        file_pos = result;
    }

    return result;
}

int BufferedFile::close()
{
    if (fd < 0)
    {
        errno = EBADF;
        return -1;
    }

    // 关闭前刷新写缓冲区
    int result = 0;
    if (write_buffer_dirty)
    {
        result = flush_write_buffer();
    }

    // 关闭文件
    int close_result = ::close(fd);
    fd = -1;

    return (result == 0) ? close_result : result;
}

int BufferedFile::flush_write_buffer()
{
    // 检查是否有数据需要写入
    if (!write_buffer_dirty || write_buf_pos == 0)
    {
        return 0;
    }

    // 循环写入数据直到全部写入
    size_t total_written = 0;
    while (total_written < write_buf_pos)
    {
        ssize_t written = ::write(fd, write_buffer + total_written, write_buf_pos - total_written);
        // 写入失败，返回错误码
        if (written <= 0)
        {
            if (errno == EINTR)
            {
                // 被信号中断，重试
                continue;
            }
            return -1;
        }
        total_written += written;
    }

    // 清空写缓冲区状态
    write_buf_pos = 0;
    write_buffer_dirty = false;
    return 0;
}

int BufferedFile::fill_read_buffer()
{
    // 清空读缓冲区状态
    read_buf_pos = 0;

    ssize_t bytes_read = ::read(fd, read_buffer, BUFFER_SIZE);
    // 检查读取结果，返回读取的字节数或错误码
    if (bytes_read > 0)
    {
        read_buf_size = bytes_read;
        return bytes_read;
    }

    read_buf_size = 0;
    return bytes_read;
}