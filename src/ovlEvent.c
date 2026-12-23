#include "common.h"

// Run every entry of an overlay's event table that matches the event number.
void ovlEventCall(OvlEntrypoint *table, s16 event) {
    OvlEntrypoint *entry = table;

    for (; entry->index >= 0; entry++) {
        if (entry->index == event) {
            entry->fn();
        }
    }
}
