// A frame profiler that records colored timing samples for graphics and interrupt work. The code
// that draws the bars is stubbed out. Start with HuProfInit and HuProfRecordSample.

#include "common.h"
#include "PR/os.h"

#define PROF_MAX_SAMPLES 10

typedef struct
{
    s16 unk0;
    s16 unk2;
} ProfTaskConfig;

typedef struct
{
    s32 unk0;
    s16 sampleCount;
    s32 unk8;
    s32 colors[PROF_MAX_SAMPLES];     // 000C
    u32 startTimes[PROF_MAX_SAMPLES]; // 0034
    u32 endTimes[PROF_MAX_SAMPLES];
} ProfSampleBuff;

OSTime HuProfSampleEnd(ProfSampleBuff *buffer, s16 sampleIdx);

extern ProfTaskConfig HuProfGfxBarPos;
extern ProfTaskConfig HuProfRspBarPos;
extern OSMesgQueue HuProfMesgQ;
extern void *HuProfMesgBuf;
extern OSMesg HuProfTask;
extern s32 HuProfTaskFlags;
extern u8 *HuProfTaskUcodeBoot;
extern s32 HuProfTaskUcodeBootSize;
extern s32 HuProfTaskUcode;
extern s32 HuProfTaskUcodeSize;
extern s32 HuProfTaskUcodeData;
extern s32 HuProfTaskUcodeDataSize;
extern s32 HuProfTaskDramStackSize;
extern u8 *HuProfTaskDataPtr;
extern s32 HuProfTaskDataSize;
extern s32 HuProfTaskYieldDataSize;
extern OSMesgQueue *HuProfTaskMesgQueue;
extern s32 HuProfTaskMesg;
extern Gfx HuProfGfxBuf[];
extern s32 *gUCodeAddresses;
extern long long int rspbootTextStart[];

// Sets up the profiler's graphics task and message queue. The x/y pairs are stored for the two
// sample buffers (probably bar positions).
void HuProfInit(s16 ucodeNo, s16 gfxX, s16 gfxY, s16 intX, u16 intY) {
    HuProfGfxBarPos.unk0 = gfxX;
    HuProfGfxBarPos.unk2 = gfxY;
    HuProfRspBarPos.unk0 = intX;
    HuProfRspBarPos.unk2 = intY;
    HuProfTaskMesgQueue = &HuProfMesgQ;
    HuProfTaskMesg = 0;
    HuProfTask = (OSMesg)1;
    HuProfTaskFlags = 2;
    HuProfTaskUcodeBoot = (u8 *)&rspbootTextStart;
    HuProfTaskUcodeBootSize = (u32)&rspbootTextEnd - (u32)&rspbootTextStart;
    HuProfTaskUcodeSize = 0x1000;
    HuProfTaskUcodeDataSize = 0x800;
    HuProfTaskDramStackSize = 0x400;
    HuProfTaskDataPtr = (u8 *)&HuProfGfxBuf;
    HuProfTaskDataSize = 0;
    HuProfTaskYieldDataSize = 0xC00;
    HuProfTaskUcode = gUCodeAddresses[ucodeNo * 2];
    HuProfTaskUcodeData = gUCodeAddresses[(ucodeNo * 2) | 1];
    osCreateMesgQueue(&HuProfMesgQ, &HuProfMesgBuf, 3);
}

extern u32 HuProfRspTime;

// Notes the time and waits for the profiler's task to finish.
void HuProfRecordAwaitRsp(void) {
    HuProfRspTime = (u32)osGetTime();
    while (osRecvMesg(&HuProfMesgQ, NULL, 0) == 0)
        ;
}

// Starts a timing sample shown in the given color. Returns its index, or -1 if full.
s16 HuProfRecordSample(ProfSampleBuff *buffer, s32 red, s32 green, u32 blue) {

    if (buffer->sampleCount >= PROF_MAX_SAMPLES) {
        return -1;
    }

    buffer->startTimes[buffer->sampleCount] = (u32)osGetTime();
    buffer->colors[buffer->sampleCount] = (((((red << 8) & 0xF800) | ((green * 8) & 0x7C0) | ((blue >> 2) & 0x3E)) | 1) << 0x10) | (((red << 8) & 0xF800) | ((green * 8) & 0x7C0) | ((blue >> 2) & 0x3E) | 1);

    return buffer->sampleCount++;
}

// Ends a sample and returns how long it took.
OSTime HuProfSampleEnd(ProfSampleBuff *buffer, s16 sampleIdx) {

    if (sampleIdx >= 0) {
        buffer->endTimes[sampleIdx] = (u32)osGetTime();
    }

    return buffer->endTimes[sampleIdx] - buffer->startTimes[sampleIdx];
}

extern ProfSampleBuff HuProfSampleBuf;

// Starts a sample in the first buffer.
s16 HuProfGfxSampleStart(u8 red, u8 green, u8 blue) {
    return HuProfRecordSample(&HuProfSampleBuf, red, green, blue);
}

// Ends a sample in the first buffer.
void HuProfGfxSampleEnd(s16 sampleIdx) {
    HuProfSampleEnd(&HuProfSampleBuf, sampleIdx);
}

extern ProfSampleBuff HuProfIntSampleBuf;

// Starts a sample in the second buffer with interrupts off.
s16 HuProfIntSampleStart(u8 red, u8 green, u8 blue) {
    s16 sampleIdx;
    u32 mask;

    mask = osSetIntMask(1U);
    sampleIdx = HuProfRecordSample(&HuProfIntSampleBuf, red, green, blue);
    osSetIntMask(mask);
    return sampleIdx;
}

// Ends a sample in the second buffer with interrupts off.
void HuProfIntSampleEnd(s16 sampleIdx) {
    u32 mask;

    mask = osSetIntMask(1U);
    HuProfSampleEnd(&HuProfIntSampleBuf, sampleIdx);
    osSetIntMask(mask);
}

extern s16 D_800B246C_main;

// Empties the first buffer and stamps the frame time.
void HuProfGfxReset(void) {
    u32 mask;

    D_800B246C_main = 0;
    mask = osSetIntMask(1U);
    HuProfSampleBuf.unk0 = HuProfRspTime;
    osSetIntMask(mask);
}

extern ProfSampleBuff HuProfSampleBufDisp;

// Copies the first buffer for display.
void HuProfGfxCopy(void) {
    u32 mask;

    mask = osSetIntMask(1);
    bcopy(&HuProfSampleBuf, &HuProfSampleBufDisp, sizeof(ProfSampleBuff));
    osSetIntMask(mask);
}

extern s16 D_800B24F4_main;

// Empties the second buffer and stamps the frame time.
void HuProfIntReset(void) {
    D_800B24F4_main = 0;
    HuProfIntSampleBuf.unk0 = HuProfRspTime;
}

// Empty.
void HuProfStub(void) {
}

// Stubbed out: the bar drawing code is not in the game.
Gfx *HuProfBarsDraw(ProfSampleBuff *samples, Gfx *gfx, s32 row) {
    return gfx;
}

extern u64 *HuProfTaskDramStack;
extern s32 HuProfTaskOutputBuff;
extern s32 HuProfTaskOutputBuffSize;
extern s32 HuProfTaskYieldDataPtr;
extern OSMesgQueue HuSchedTaskMesgQ;
extern u64 *gThread3Stack;
extern s32 gThreadOutStack;
extern s32 gThreadOutStackSize;
extern s32 gThreadYieldStack;

// Builds the profiler's display list and hands it to the scheduler.
void HuProfDraw(void) {
    Gfx *gfx = HuProfGfxBuf;

    HuProfTaskDramStack = gThread3Stack;
    HuProfTaskYieldDataPtr = gThreadYieldStack;
    HuProfTaskOutputBuff = gThreadOutStack;
    HuProfTaskOutputBuffSize = gThreadOutStackSize;
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_FILL);
    gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
    gfx = HuProfBarsDraw(&HuProfSampleBufDisp, gfx, 0);
    gfx = HuProfBarsDraw(&HuProfIntSampleBuf, gfx, 2);
    gDPFullSync(gfx++);
    gSPEndDisplayList(gfx++);
    osJamMesg(&HuSchedTaskMesgQ, &HuProfTask, 0);
}
