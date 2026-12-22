#include "common.h"

extern OvlEntrypoint D_8010B7D0_w10;

// Entry point: run the handler for the event this overlay was called with.
void w10_OvlMain(void) {
    ovlEventCall(&D_8010B7D0_w10, omovlevtno);
}
