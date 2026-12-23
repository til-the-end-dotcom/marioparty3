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

extern u8 D_8008F1C0_main;
extern ProfTaskConfig D_800B246E_main;
extern ProfTaskConfig D_800B24F6_main;
extern OSMesgQueue D_800B2578_main;
extern void *D_800B2590_main;
extern OSMesg D_800B25A0_main;
extern s32 D_800B25A4_main;
extern u8 *D_800B25A8_main;
extern s32 D_800B25AC_main;
extern s32 D_800B25B0_main;
extern s32 D_800B25B4_main;
extern s32 D_800B25B8_main;
extern s32 D_800B25BC_main;
extern s32 D_800B25C4_main;
extern u8 *D_800B25D0_main;
extern s32 D_800B25D4_main;
extern s32 D_800B25DC_main;
extern OSMesgQueue *D_800B25E0_main;
extern s32 D_800B25E4_main;
extern Gfx D_800B25F0_main[];
extern s32 *gUCodeAddresses;
extern long long int rspbootTextStart[];

// Sets up the profiler's graphics task and message queue. The x/y pairs are stored for the two
// sample buffers (probably bar positions).
void HuProfInit(s16 ucodeNo, s16 gfxX, s16 gfxY, s16 intX, u16 intY) {
    D_800B246E_main.unk0 = gfxX;
    D_800B246E_main.unk2 = gfxY;
    D_800B24F6_main.unk0 = intX;
    D_800B24F6_main.unk2 = intY;
    D_800B25E0_main = &D_800B2578_main;
    D_800B25E4_main = 0;
    D_800B25A0_main = (OSMesg)1;
    D_800B25A4_main = 2;
    D_800B25A8_main = (u8 *)&rspbootTextStart;
    D_800B25AC_main = (u32)&rspbootTextEnd - (u32)&rspbootTextStart;
    D_800B25B4_main = 0x1000;
    D_800B25BC_main = 0x800;
    D_800B25C4_main = 0x400;
    D_800B25D0_main = (u8 *)&D_800B25F0_main;
    D_800B25D4_main = 0;
    D_800B25DC_main = 0xC00;
    D_800B25B0_main = gUCodeAddresses[ucodeNo * 2];
    D_800B25B8_main = gUCodeAddresses[(ucodeNo * 2) | 1];
    osCreateMesgQueue(&D_800B2578_main, &D_800B2590_main, 3);
}

extern u32 D_800B2574_main;

// Notes the time and waits for the profiler's task to finish.
void HuProfRecordAwaitRsp(void) {
    D_800B2574_main = (u32)osGetTime();
    while (osRecvMesg(&D_800B2578_main, NULL, 0) == 0)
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

extern ProfSampleBuff D_800B2468_main;

// Starts a sample in the first buffer.
s16 HuProfGfxSampleStart(u8 red, u8 green, u8 blue) {
    return HuProfRecordSample(&D_800B2468_main, red, green, blue);
}

// Ends a sample in the first buffer.
void HuProfGfxSampleEnd(s16 sampleIdx) {
    HuProfSampleEnd(&D_800B2468_main, sampleIdx);
}

extern ProfSampleBuff D_800B24F0_main;

// Starts a sample in the second buffer with interrupts off.
s16 HuProfIntSampleStart(u8 red, u8 green, u8 blue) {
    s16 sampleIdx;
    u32 mask;

    mask = osSetIntMask(1U);
    sampleIdx = HuProfRecordSample(&D_800B24F0_main, red, green, blue);
    osSetIntMask(mask);
    return sampleIdx;
}

// Ends a sample in the second buffer with interrupts off.
void HuProfIntSampleEnd(s16 sampleIdx) {
    u32 mask;

    mask = osSetIntMask(1U);
    HuProfSampleEnd(&D_800B24F0_main, sampleIdx);
    osSetIntMask(mask);
}

extern s16 D_800B246C_main;

// Empties the first buffer and stamps the frame time.
void HuProfGfxReset(void) {
    u32 mask;

    D_800B246C_main = 0;
    mask = osSetIntMask(1U);
    D_800B2468_main.unk0 = D_800B2574_main;
    osSetIntMask(mask);
}

extern ProfSampleBuff D_800B23E0_main;

// Copies the first buffer for display.
void HuProfGfxCopy(void) {
    u32 mask;

    mask = osSetIntMask(1);
    bcopy(&D_800B2468_main, &D_800B23E0_main, sizeof(ProfSampleBuff));
    osSetIntMask(mask);
}

extern s16 D_800B24F4_main;

// Empties the second buffer and stamps the frame time.
void HuProfIntReset(void) {
    // D_800B24F0_main.sampleCount = 0;
    D_800B24F4_main = 0;
    D_800B24F0_main.unk0 = D_800B2574_main;
}

// Empty.
void func_8004D878_main(void) {
}

// Stubbed out: the bar drawing code is not in the game.
Gfx *HuProfBarsDraw(ProfSampleBuff *samples, Gfx *gfx, s32 row) {
    return gfx;
}

extern u64 *D_800B25C0_main;
extern s32 D_800B25C8_main;
extern s32 D_800B25CC_main;
extern s32 D_800B25D8_main;
extern s32 D_800B25F4_main;
extern s32 D_800B25FC_main;
extern s32 D_800B2604_main;
extern OSMesgQueue D_800CC3C0_main;
extern u64 *gThread3Stack;
extern s32 gThreadOutStack;
extern s32 gThreadOutStackSize;
extern s32 gThreadYieldStack;

// Builds the profiler's display list and hands it to the scheduler.
void HuProfDraw(void) {
    Gfx *gfx = D_800B25F0_main;

    D_800B25C0_main = gThread3Stack;
    D_800B25D8_main = gThreadYieldStack;
    D_800B25C8_main = gThreadOutStack;
    D_800B25CC_main = gThreadOutStackSize;
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_FILL);
    gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
    gfx = HuProfBarsDraw(&D_800B23E0_main, gfx, 0);
    gfx = HuProfBarsDraw(&D_800B24F0_main, gfx, 2);
    gDPFullSync(gfx++);
    gSPEndDisplayList(gfx++);
    osJamMesg(&D_800CC3C0_main, &D_800B25A0_main, 0);
}
