#ifndef _INPUT_H
#define _INPUT_H

#include "common.h"

extern u16 ContBtnDown[];
extern s16 ContBtnRep[];
extern s16 HuPadRepeatTimerTbl[];
extern u16 ContBtnPrev[];
extern u16 ContBtn[];

extern s8 HuPadStkX[];
extern s16 HuPadBtn[];
extern s8 HuPadStkY[];

void ContDataInit(void);
void ContDataUpdate(void);

#endif