#include "common.h"

void func_80105B64_duel04(void);
void func_80105BA0_duel04(void);
void func_8010DA88_duel04(void);
void duel04_BoardResume(void);

OvlEntrypoint D_80119C70_duel04[] = {
    { 0, func_80105B64_duel04 },
    { 1, func_80105BA0_duel04 },
    { 2, func_8010DA88_duel04 },
    { 3, duel04_BoardResume },
    { -1, NULL }
};

// Entry point: run the handler for the event this overlay was called with.
void duel04_OvlMain(void) {
    ovlEventCall(D_80119C70_duel04, omovlevtno);
}
