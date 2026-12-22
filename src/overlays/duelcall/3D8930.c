#include "common.h"
#include "duelcall.h"

OvlEntrypoint duelcall_OvlEntryTable[] = {
    { 0, DuelCall_Start },
    { 1, DuelCall_Next },
    { 2, DuelCall_Leave },
    { -1, NULL }
};

// Runs the entry of duelcall_OvlEntryTable picked by omovlevtno.
void DuelCall_OverlayMain(void) {
    ovlEventCall(duelcall_OvlEntryTable, omovlevtno);
}
