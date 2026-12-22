#include "common.h"

void duel04_GameStart(void);
void duel04_GameInit(void);
void duel04_BoardStart(void);
void duel04_BoardResume(void);

OvlEntrypoint duel04_OvlEntryTbl[] = {
    { 0, duel04_GameStart },
    { 1, duel04_GameInit },
    { 2, duel04_BoardStart },
    { 3, duel04_BoardResume },
    { -1, NULL }
};

// Entry point: run the handler for the event this overlay was called with.
void duel04_OvlMain(void) {
    ovlEventCall(duel04_OvlEntryTbl, omovlevtno);
}
