#include "common.h"
#include "storyDebug.h"

OvlEntrypoint storyDebug_OverlayEntryTbl[] = {
    { 0, storyDebug_Init },
    { -1, NULL }
};

// Overlay entry: runs the entry point selected by omovlevtno.
void storyDebug_OverlayMain(void) {
    ovlEventCall(storyDebug_OverlayEntryTbl, omovlevtno);
}
