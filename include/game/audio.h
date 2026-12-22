#ifndef _AUDIO_H
#define _AUDIO_H

#include "ultra64.h"

s16 HuAudSeqPlay(s16 musId);
s32 HuSndMusStart(s32 arg0);
s16 HuAudSubSeqPlay(s16);
void HuAudSeqFadeOut(s16 speed);
s16 HuAudFXPlay(s16 seId);
void HuAudFXVolSet(s16, s8);
void HuAudFXFadeOutAll(s16);
void HuAudFXPitchSet(s32 seNo, s32 pitch);
s16 CharFXPlay(s16 seId, u8 charNo);
s32 HuAudFXPlayPlayer(s16 arg0, s16 arg1);
s16 HuAudFXPlayPlayerChecked(s16, s16);
s16 CharFXPlayPlayer(s16, s16);
void HuAudFXStop(s32 seNo);
void HuAudFXFadeOut(s16, s16);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);

#endif
