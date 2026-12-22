#include "common.h"
#include "duel01.h"

void duel01_GameStart(void);
void duel01_GameInit(void);
void duel01_BoardStart(void);
void duel01_BoardResume(void);

OvlEntrypoint duel01_OvlEntryTbl[] = {
    { 0, duel01_GameStart },
    { 1, duel01_GameInit },
    { 2, duel01_BoardStart },
    { 3, duel01_BoardResume },
    { -1, NULL }
};

// Entry point: run the handler for the event this overlay was called with.
void duel01_OvlMain(void) {
    ovlEventCall(duel01_OvlEntryTbl, omovlevtno);
}
