#include "common.h"

void MB3_BoardInit(void);
void MB3_SaveInit(void);
void MB3_Create(void);
void MB3_BoardReload(void);
void MB3Ev_OpStarMapView(void);

OvlEntrypoint mb3_OvlEntryTbl[] = {
    { 0, MB3_BoardInit },
    { 1, MB3_SaveInit },
    { 2, MB3_Create },
    { 3, MB3_BoardReload },
    { 4, MB3Ev_OpStarMapView },
    { -1, NULL },
};

// Overlay entry: runs the entry point selected by omovlevtno.
void MB3_OvlMain(void) {
    ovlEventCall(mb3_OvlEntryTbl, omovlevtno);
}
