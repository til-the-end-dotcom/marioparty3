#ifndef SLERROR_H
#define SLERROR_H

// Save data error screen (overlay slerror).
//
// Shows one picture for each problem flagged in D_800D20EC_main, waits for a button after each,
// then goes to overlay 0x58.
//
// Unnamed shared functions used (meanings inferred from use):
//   espFileLoad  loads a sprite from a data file
//   espDispOn / espDispOff  show / hide a sprite slot
//   espKill  frees a sprite slot

#include "common.h"

extern OvlEntrypoint slError_OverlayEntryTbl;
extern u8 D_800D20EC_main;
extern s16 slError_SprId[];
extern s16 slError_SprSlot[];

void slError_Main(void);
void slError_OverlayMain(void);
void slError_Entry0(void);
void slError_Entry1(void);

#endif
