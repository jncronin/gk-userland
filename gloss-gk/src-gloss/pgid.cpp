#include <unistd.h>
#include <errno.h>

extern "C" int setpgid(pid_t pid, pid_t pgid)
{
    errno = ENOSYS;
    return -1;
}
