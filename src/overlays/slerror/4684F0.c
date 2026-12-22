#include "common.h"
#include "slError.h"

// Overlay entry: runs the entry point selected by omovlevtno.
void slError_OverlayMain(void) {
    ovlEventCall(&slError_OverlayEntryTbl, omovlevtno);
}
