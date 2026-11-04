#include "syscalls.h"
#include "deferred.h"
#include "gk.h"

int GK_SetOled(int pid, int scr_id, int fd, unsigned int w, unsigned int h,
    unsigned int pf, unsigned int stride)
{
    __syscall_setoled_params p;
    p.pid = pid;
    p.scr_id = scr_id;
    p.fd = fd;
    p.w = w;
    p.h = h;
    p.pf = pf;
    p.stride = stride;

    return deferred_call(__syscall_setoled, &p);
}
