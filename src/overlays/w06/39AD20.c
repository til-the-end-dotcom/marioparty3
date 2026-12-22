#include "common.h"

void MB6_BoardInit(void);
void MB6_SaveInit(void);
void MB6_Create(void);
void MB6_BoardReload(void);
void MB6Ev_OpStarMapView(void);

OvlEntrypoint mb6_OvlEntryTbl[] = {
    { 0, MB6_BoardInit },
    { 1, MB6_SaveInit },
    { 2, MB6_Create },
    { 3, MB6_BoardReload },
    { 4, MB6Ev_OpStarMapView },
    { -1, NULL },
};

// Overlay entry: runs the entry point selected by omovlevtno.
void MB6_OvlMain(void) {
    ovlEventCall(mb6_OvlEntryTbl, omovlevtno);
}
