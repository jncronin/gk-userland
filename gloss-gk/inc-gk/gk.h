#ifndef GK_H
#define GK_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "_gk_gpu.h"
#include "_gk_event.h"
#include "_gk_proccreate.h"
#include "_gk_scancodes.h"
#include "_gk_memaddrs.h"

#include <stdlib.h>
#include <stdint.h>
#include <sys/types.h>

ssize_t GK_GPUEnqueueMessages(const struct gpu_message *msgs, size_t nmsg);

struct __gk_cmd_list_header
{
    size_t __max_cmds;
    size_t __ncmds;
};

#define GK_GPU_CommandList(name, ncmds) \
    struct __gk_cmd_list_ ## name ## _ ## ncmds { \
        struct __gk_cmd_list_header hdr; \
        struct gpu_message msgs[ncmds]; \
    } name = { { ncmds, 0 } };

int GK_GPUResetCommandList(void *cmdlist);
int GK_GPUClearScreen(void *cmdlist);
int GK_GPUBlitScreen(void *cmdlist, const void *src, size_t w, size_t h, size_t bpp, size_t stride);
int GK_GPUBlitScreenNoBlend(void *cmdlist, const void *src, size_t w, size_t h, size_t bpp, size_t stride);
int GK_GPUBlitScreenNoBlendEx(void *cmdlist, const void *src, size_t x, size_t y, size_t w, size_t h, size_t bpp, size_t stride);
int GK_GPUFlipBuffers(void *cmdlist, void **next_buffer);
int GK_GPUFlipBuffersEx(void *cmdlist, void **next_buffer, void **old_buffer);
int GK_GPUFlush(void *cmdlist);
int GK_GPUCleanCache(void *cmdlist, const void *src, size_t w, size_t h, size_t bpp, size_t stride);
int GK_GPUSetScreenMode(void *cmdlist, size_t w, size_t h, unsigned int pf);
int GK_GPUSetScreenModeEx(void *cmdlist, size_t w, size_t h, unsigned int pf, int refresh);
#if __GAMEKID__ >= 4
int GK_GPUCreateRenderBufferNext(int id);
int GK_GPUGetRenderBuffer();
void *GK_GPUFlipScreen();
#endif
int GK_ICACHEInvalidate();
int GK_EventPeek(struct Event *ev);
int GK_EventSend(pid_t pid, struct Event *ev);
int GK_GPUGetScreenMode(size_t *w, size_t *h, unsigned int *pf);
int GK_GPUGetScreenModeEx(size_t *w, size_t *h, unsigned int *pf, int *refresh);
int GK_GPUSetBrightness(unsigned int bright);
int GK_WindowSetTitle(const char *title);
int GK_CacheFlush(void *addr, size_t len, int is_exec);
int GK_CreateProcess(const char *fname, const struct proccreate_t *pcinfo, pid_t *pid);
pid_t GK_GetFocusProcess();
int GK_GPUGetScreenModeForProcess(pid_t pid, size_t *w, size_t *h, unsigned int *pf, int *refresh);
int GK_GetProcessName(pid_t pid, char *name, size_t len);
int GK_WifiEnable(int enable);
int GK_RawSDEnable(int enable);

int GK_AudioSetMode(int nchan, int nbits, int freq, size_t buf_size_bytes);
int GK_AudioSetModeEx(int nchan, int nbits, int freq, size_t buf_size_bytes, size_t nbufs);
int GK_AudioEnable(int enable);
int GK_AudioQueueBuffer(const void *buffer, void **next_buffer);
int GK_AudioWaitFree();
int GK_AudioSetFreq(int freq);
int GK_AudioGetBufferPos(size_t *nbufs, size_t *curbuf, size_t *buflen, size_t *bufpos,
    int *nchan, int *nbits, int *freq);
int GK_AudioSetVolume(int vol);

int GK_GetProcessData(pid_t pid, char *buf, size_t n);
int GK_SetProcessData(pid_t pid, const char *buf, size_t n);

int GK_NemaEnable(void **rb, pthread_mutex_t *eof_mutex, void **cl_a, void **cl_b, void **ones, void **zeros);

int GK_SetLED(int led_id, uint32_t color);

int GK_SetSupervisorVisible(int visible, int screen);

int GK_SetSupervisorVisibleEx(int visible, const struct gk_supervisor_visible_region *regions, size_t nregions);

uint64_t GK_GetCurUs();

int GK_GetJoystickAxes(int *x, int *y);
int GK_GetTiltAxes(int *x, int *y);

int GK_DMABufAlloc(size_t len);
int GK_SetCursor(int fd, unsigned int w, unsigned int h, unsigned int hx, unsigned int hy,
    unsigned int alpha, unsigned int pf, unsigned int stride);
int GK_WarpCursor(unsigned int x, unsigned int y);

int GK_SetOled(int pid, int scr_id, int fd, unsigned int w, unsigned int h,
    unsigned int pf, unsigned int stride);

int GK_WifiClearNetworks();
int GK_WifiAddOpenNetwork(const char *ssid, int ch);
int GK_WifiAddPSKNetwork(const char *ssid, int ch, const char *psk);

int GK_Shutdown(int reboot);

int GK_SetTZ(const char *tzval);

#if __GAMEKID__ >= 4
int GK_GetJoystickBAxes(int *x, int *y);
int GK_GetThrottle(int *y);

int GK_GetJoystickAxesEx(unsigned int axis_pair, int *x, int *y, int is_raw);
int GK_SetJoystickCalibration(unsigned int axis_pair,
    int left, int right, int top, int bottom, int middle_x, int middle_y);
int GK_SetJoystickDeadzones(unsigned int digital_deadzone, unsigned int analog_deadzone);

int GK_SetGoldenThread(pthread_t tid);

int GK_SetScreenMode(size_t *w, size_t *h, unsigned int *pf, int *refresh);
#endif

#define GK_AUDIO_MAX_BUFFER_SIZE    (16*1024)

#ifdef __cplusplus
}
#endif

#endif
