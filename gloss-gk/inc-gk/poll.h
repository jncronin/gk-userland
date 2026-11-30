#ifndef POLL_H
#define POLL_H

#include "_gk_poll.h"

#ifdef __cplusplus
extern "C" {
#endif

int poll(struct pollfd[], nfds_t, int);

#ifdef __cplusplus
}
#endif

#endif
