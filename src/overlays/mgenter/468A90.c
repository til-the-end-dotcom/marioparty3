#include "common.h"
#include "mgEnter.h"

extern OvlEntrypoint mgEnter_EventTable;

// Overlay entry point.
void mgEnter_OverlayMain(void) {
    ovlEventCall(&mgEnter_EventTable, omovlevtno);
}
