#include "common.h"

// Run every entry of an overlay's event table that matches the event number.
void ovlEventCall(OvlEntrypoint *arg0, s16 arg1) {
    OvlEntrypoint *entry = arg0;

    for (; entry->index >= 0; entry++) {
        if (entry->index == arg1) {
            entry->fn();
        }
    }
}
