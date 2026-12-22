#include "common.h"
#include "w02.h"

OvlEntrypoint mb2_OvlEntryTable[] = {
    { 0, MB2_BoardInit },
    { 1, MB2_SaveInit },
    { 2, MB2_Create },
    { 3, MB2_BoardReload },
    { 4, MB2Ev_OpStarMapView },
    { -1, NULL },
};

// Runs the entry of MB2_ovlEntryTable picked by omovlevtno.
void MB2_OverlayMain(void) {
    ovlEventCall(mb2_OvlEntryTable, omovlevtno);
}
