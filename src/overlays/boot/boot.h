#ifndef BOOT_H
#define BOOT_H

// boot: the logo screens shown at power-on, followed by the opening.

#include "common.h"

// Data
extern Process *boot_LogoProcess;

// Functions
void Boot_Entry0(void);
void Boot_Entry1(void);
void Boot_ExitCheck(omObjData *);
void Boot_LogoProc(void);
void Boot_ExitWait(omObjData *);
void Boot_Init(void);
void Boot_SkipCheck(omObjData *);

#endif
