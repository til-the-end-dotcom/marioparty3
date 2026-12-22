#include "common.h"
#include "boardcall.h"

OvlEntrypoint boardcall_ovlEntryTable[] = {
    { 0, BoardCall_Start },
    { 1, BoardCall_Next },
    { 2, BoardCall_Leave },
    { -1, NULL },
};

// Runs the entry of boardcall_ovlEntryTable picked by omovlevtno.
void BoardCall_OverlayMain(void) {
    ovlEventCall(boardcall_ovlEntryTable, omovlevtno);
}
