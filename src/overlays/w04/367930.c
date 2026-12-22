#include "common.h"

void MB4_GameStart(void);
void MB4_GameInit(void);
void MB4_BoardStart(void);
void MB4_BoardResume(void);
void MB4Ev_OpStarMapView(void);

OvlEntrypoint mb4_OvlEntryTbl[] = {
    { 0, MB4_GameStart },
    { 1, MB4_GameInit },
    { 2, MB4_BoardStart },
    { 3, MB4_BoardResume },
    { 4, MB4Ev_OpStarMapView },
    { -1, NULL },
};

// Entry point: run the handler for the event this overlay was called with.
void MB4_OvlMain(void) {
    ovlEventCall(mb4_OvlEntryTbl, omovlevtno);
}
