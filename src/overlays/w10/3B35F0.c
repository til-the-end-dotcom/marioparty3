#include "common.h"

extern OvlEntrypoint w10_OvlEvtTbl;

// Entry point: run the handler for the event this overlay was called with.
void w10_OvlMain(void) {
    ovlEventCall(&w10_OvlEvtTbl, omovlevtno);
}
