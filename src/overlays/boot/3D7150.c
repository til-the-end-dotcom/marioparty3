#include "common.h"
#include "boot.h"

/* .data */
OvlEntrypoint boot_OvlEntryTable[] = {
    { 0, Boot_Entry0 },
    { 1, Boot_Entry1 },
    { -1, NULL },
};

// Runs the entry of boot_OvlEntryTable picked by omovlevtno.
void Boot_OverlayMain(void) {
    ovlEventCall(boot_OvlEntryTable, omovlevtno);
}
