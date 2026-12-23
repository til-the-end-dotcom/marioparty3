// Controller input. The SI thread puts raw reads into an 8 entry ring.
// Once a frame FlushController folds the waiting reads into the button and
// stick arrays: HuPadBtn held, HuPadBtnDown newly pressed, HuPadBtnRep pressed
// with auto repeat, HuPadStkX and HuPadStkY stick x and y.

#include "common.h"
#include "siman.h"
#include "pad.h"

// Count the connected controllers, up to *channel, and clear their state.
s32 _InitController(u16 *channel) {
    OSContStatus contStat[MAXCONTROLLERS];
    u8 pattern;
    s16 i;

    osContInit(&siEventMesgQ, &pattern, contStat);

    HuPadReadCnt = HuPadTakeNo = HuPadReadNo = 0;
    gNumOfControllers = 0;

    for (i = 0; i < MAXCONTROLLERS; ++i) {
        if (((pattern >> i) & 1) && ((contStat[i].errno & CONT_NO_RESPONSE_ERROR) == 0)) {
            if (++gNumOfControllers == *channel) {
                break;
            }
        }

        HuPadBtn[i] =
            HuPadBtnDown[i] =
                HuPadBtnPrev[i] =
                    HuPadBtnRep[i] =
                        0;
        HuPadStkXAccum[i] =
            HuPadStkYAccum[i] =
                0;
        HuPadStkY[i] = 0;
        HuPadStkX[i] = 0;
        HuPadConnectedF[i] = 0;
    }

    osContSetCh(*channel);
    return 0;
}

// Set up controller reading. Bit 0 of flags reads automatically every retrace.
// Returns the number of controllers.
s16 InitController(s16 ch, s32 flags) {
    HuSiMessage siMesg;
    RequestSIFunction(&siMesg, (void *)&_InitController, &ch, 1);

    HuPadAutoReadF = 0;

    if (flags & 1) {
        SetAutoReadController();
    }

    SetStickValueLimit(0x46, 0x46);
    osCreateMesgQueue(&HuPadSerialMesgQ, &HuPadSerialMesgBuf, 1);
    osSendMesg(&HuPadSerialMesgQ, 0, 1);

    return gNumOfControllers;
}

// Read the pads into the ring. Runs on the SI thread. Skipped if the ring is full.
s32 _ReadController(s32 unused) {
    osRecvMesg(&HuPadSerialMesgQ, 0, 1);

    if (HuPadReadCnt < 8) {
        osSendMesg(&HuPadSerialMesgQ, 0, 1);
        osContStartReadData(&siEventMesgQ);
        osRecvMesg(&siEventMesgQ, 0, 1);
        osContGetReadData(&HuPadContData[HuPadReadNo * 4]); //?
        osRecvMesg(&HuPadSerialMesgQ, 0, 1);

        ++HuPadReadCnt;

        if (++HuPadReadNo >= 8) {
            HuPadReadNo = 0;
        }
    }

    osSendMesg(&HuPadSerialMesgQ, 0, 1);
    return 0;
}

// Ask the SI thread for one read, without waiting.
void ReadController(void) {
    osRecvMesg(&HuPadSerialMesgQ, NULL, 1);
    if (HuPadReadCnt < 8) {
        RequestSIFunction(&HuPadReadSiMesgTbl[HuPadReadNo], &_ReadController, 0, 0);
    }
    osSendMesg(&HuPadSerialMesgQ, NULL, 1);
}

// Set the largest stick value reported on each axis.
void SetStickValueLimit(s8 limitX, s8 limitY) {
    HuPadStkLimitX = limitX;
    HuPadStkLimitY = limitY;
}

#define MAX_CONTROLLERS 4

// Take one read from the ring. Stick values within 9 of center become 0.
// Returns the number of reads that were waiting.
s16 UpdateController(void) {
    s16 i;
    s16 waiting;
    u16 buttons;
    OSContPad *pads;
    u8 temp;

    osRecvMesg(&HuPadSerialMesgQ, 0, 1);
    waiting = HuPadReadCnt;

    if (waiting != 0) {
        --HuPadReadCnt;

        pads = &HuPadContData[HuPadTakeNo * 4];
        ++HuPadTakeNo;
        if (HuPadTakeNo >= 8) {
            HuPadTakeNo = 0;
        }

        for (i = 0; i < MAX_CONTROLLERS; i++) {
            HuPadConnectedF[i] = pads[i].errno != 8;
            buttons =
                HuPadBtn[i] = pads[i].button;
            HuPadStkX[i] = pads[i].stick_x;
            HuPadStkXAccum[i] = HuPadStkX[i];
            HuPadStkYAccum[i] =
                HuPadStkY[i] = pads[i].stick_y;
            HuPadBtnDown[i] = buttons & (buttons ^ HuPadBtnPrev[i]);
            if (HuPadBtnPrev[i] == buttons) {
                if (!(--HuPadRepTimer[i] & 0xFF)) {
                    HuPadBtnRep[i] = buttons;
                    HuPadRepTimer[i] = 0xA;
                } else {
                    HuPadBtnRep[i] = 0;
                }
            } else {
                HuPadBtnRep[i] = HuPadBtnDown[i];
                HuPadRepTimer[i] = 0x1E;
            }

            temp = HuPadStkX[i] + 9;

            if (temp < 0x13) {
                HuPadStkX[i] = 0;
            } else if (HuPadStkX[i] > HuPadStkLimitX) {
                HuPadStkX[i] = HuPadStkLimitX;
            } else if (HuPadStkX[i] < -HuPadStkLimitX) {
                HuPadStkX[i] = -HuPadStkLimitX;
            }

            temp = HuPadStkY[i] + 9;

            if (temp < 0x13) {
                HuPadStkY[i] = 0;
            } else if (HuPadStkY[i] > HuPadStkLimitY) {
                HuPadStkY[i] = HuPadStkLimitY;
            } else {
                if (HuPadStkY[i] < -HuPadStkLimitY) {
                    HuPadStkY[i] = -HuPadStkLimitY;
                }
            }
            HuPadBtnPrev[i] = buttons;
        }
    }
    osSendMesg(&HuPadSerialMesgQ, 0, 1);
    return waiting;
}

extern s8 HuPadStkXHist[][8];
extern s8 HuPadStkYHist[][8];
extern s16 HuPadReadCntLast;

// Take all waiting reads: presses are combined and stick values summed.
s16 FlushController(void) {
    u16 buttons[2][4];
    s16 count;
    s16 i;

    count = 0;
    if (UpdateController() > 0) {
        for (i = 0; i < 4; i++) {
            buttons[0][i] = HuPadBtnDown[i];
            buttons[1][i] = HuPadBtnRep[i];
            HuPadStkXAccum[i] = HuPadStkX[i];
            HuPadStkYAccum[i] = HuPadStkY[i];
            HuPadStkXHist[i][count] = HuPadStkX[i];
            HuPadStkYHist[i][count] = HuPadStkY[i];
        }
        count++;
        while (UpdateController() != 0) {
            for (i = 0; i < 4; i++) {
                buttons[0][i] |= HuPadBtnDown[i];
                buttons[1][i] |= HuPadBtnRep[i];
                HuPadStkXAccum[i] += HuPadStkX[i];
                HuPadStkYAccum[i] += HuPadStkY[i];
                HuPadStkXHist[i][count] = HuPadStkX[i];
                HuPadStkYHist[i][count] = HuPadStkY[i];
            }
            count++;
        }
        for (i = 0; i < 4; i++) {
            HuPadBtnDown[i] = buttons[0][i];
            HuPadBtnRep[i] = buttons[1][i];
        }
    }
    HuPadReadCntLast = count;
    return count;
}

// SI client that reads the pads every retrace.
void _AutoReadController(void) {
    _ReadController(0);
}

// Start automatic reading.
void SetAutoReadController(void) {
    if (HuPadAutoReadF != 0) {
        ResetAutoReadController();
    }
    AddSIClient(&HuPadAutoReadClient, 0, &_AutoReadController);
    HuPadAutoReadF = 1;
}

// Stop automatic reading.
void ResetAutoReadController(void) {
    if (HuPadAutoReadF != 0) {
        RemoveSIClient(&HuPadAutoReadClient);
    }
    HuPadAutoReadF = 0;
}

// TRUE if the controller answered the last read.
s32 CheckControllerRead(s16 padNum) {
    return HuPadConnectedF[padNum];
}
