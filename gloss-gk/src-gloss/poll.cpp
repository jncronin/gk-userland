#include <poll.h>
#include <stdio.h>
#include "syscalls.h"
#include "deferred.h"

extern "C" int poll(struct pollfd *fds, nfds_t nfds, int timeout)
{
    struct __syscall_poll_params p;
    struct timespec ts;
    p.fds = fds;
    p.nfds = nfds;
    if(timeout >= 0)
    {
        ts.tv_sec = timeout / 1000;
        ts.tv_nsec = (timeout * 1000000) % 1000000000;
        p.tmo_p = &ts;
    }
    else
    {
        p.tmo_p = nullptr;
    }
    
    return deferred_call(__syscall_poll, &p);
}
