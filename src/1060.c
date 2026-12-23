// The entry point and first threads of the game. Start with ultraMain.

#include "common.h"
#include "PR/os.h"

extern void HuMainThread(void *arg);

extern OSThread gInitThread;
extern u8 gThread1Stack[];
extern OSThread gMainThread;
extern u64 *gThread3Stack;

void ultraMain(void);
void thread1_idle(void *arg);

void __osInitialize_common(void);
void __osInitialize_autodetect(void);
void InitSchedulerEvent(void);
void HuFrameBufferClear(s32);

// Entry point: set up libultra, clear the frame buffers and start the first thread.
void ultraMain() {
    __osInitialize_common();
    __osInitialize_autodetect();
    InitSchedulerEvent();
    HuFrameBufferClear(3);
    osCreateThread(&gInitThread, 1, &thread1_idle, NULL, &gThread1Stack[2048], 10);
    osStartThread(&gInitThread);
}

// Start the game thread, then stay behind as the idle thread.
void thread1_idle(void *arg) {
    osCreateThread(&gMainThread, 3, &HuMainThread, arg, &gThread3Stack, 2);
    osStartThread(&gMainThread);
    osSetIntMask(0x3FFF01);
    osSetThreadPri(NULL, 0);

    // idle forever
    while (1) {}
}
