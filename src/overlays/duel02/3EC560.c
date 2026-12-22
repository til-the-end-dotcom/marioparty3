#include "common.h"

void duel02_GameStart(void);
void duel02_GameInit(void);
void duel02_BoardStart(void);
void duel02_BoardResume(void);

OvlEntrypoint duel02_OvlEntryTbl[] = {
    { 0, duel02_GameStart },
    { 1, duel02_GameInit },
    { 2, duel02_BoardStart },
    { 3, duel02_BoardResume },
    { -1, NULL }
};

// Entry point: run the handler for the event this overlay was called with.
void duel02_OvlMain(void) {
    ovlEventCall(duel02_OvlEntryTbl, omovlevtno);
}
