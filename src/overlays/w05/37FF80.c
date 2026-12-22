#include "common.h"
#include "w05.h"

OvlEntrypoint mb5_ovlEntryTable[] = {
    { 0, MB5_BoardInit },
    { 1, MB5_SaveInit },
    { 2, MB5_Create },
    { 3, MB5_BoardReload },
    { 4, MB5_OpStarMapView },
    { -1, NULL },
};

// Runs the entry of mb5_ovlEntryTable picked by omovlevtno.
void MB5_OverlayMain(void) {
    ovlEventCall(mb5_ovlEntryTable, omovlevtno);
}
