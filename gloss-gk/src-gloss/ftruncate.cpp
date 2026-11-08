#include "syscalls.h"
#include "deferred.h"
#include <fcntl.h>
#include <unistd.h>

extern "C" int ftruncate(int fd, off_t length)
{
    __syscall_ftruncate_params p { fd, length };
    return deferred_call(__syscall_ftruncate, &p);
}

extern "C" int truncate(const char *path, off_t length)
{
    auto fd = open(path, O_WRONLY);
    if(fd < 0)
        return fd;
    auto ret = ftruncate(fd, length);
    close(fd);
    return ret;
}
