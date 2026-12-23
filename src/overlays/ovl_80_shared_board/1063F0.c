// Board screen wipes, done by moving the edges of camera 0's scissor rectangle.

#include "common.h"

RectF mbScissorRect = {
    16.0f, 12.0f, 304.0f, 228.0f
};

// Show the whole board view.
void MBScissorFullSet(void) {
    mbScissorRect.x1 = 16.0f;
    mbScissorRect.y1 = 12.0f;
    mbScissorRect.x2 = 304.0f;
    mbScissorRect.y2 = 228.0f;
    CameraScissorSet(0, &mbScissorRect);
}

// Shrink the view to zero width, hiding the board.
void MBScissorClosedSet(void) {
    mbScissorRect.x1 = 16.0f;
    mbScissorRect.y1 = 12.0f;
    mbScissorRect.x2 = 16.0f;
    mbScissorRect.y2 = 228.0f;
    CameraScissorSet(0, &mbScissorRect);
}

// Move the left edge to the right over 9 frames until nothing is visible.
static void sMBScissorWipeOutProc(void) {
    s32 i;

    mbScissorRect.x1 = 16.0f;
    mbScissorRect.x2 = 304.0f;

    for (i = 0; i < 9; i++) {
        HuPrcVSleep();
        mbScissorRect.x1 += 32.0f;
        CameraScissorSet(0, &mbScissorRect);
    }
    omDelPrcObj(NULL);
}

// Start the process that does the scissor wipe out.
void MBScissorWipeOut(void) {
    omAddPrcObj(sMBScissorWipeOutProc, 0x1002, 0, 0);
}

// Move the right edge out over 9 frames until the whole view is visible.
static void sMBScissorWipeInProc(void) {
    s32 i;

    mbScissorRect.x1 = 16.0f;
    mbScissorRect.x2 = 16.0f;

    for (i = 0; i < 9; i++) {
        HuPrcVSleep();
        mbScissorRect.x2 += 32.0f;
        CameraScissorSet(0, &mbScissorRect);
    }

    omDelPrcObj(NULL);
}

// Start the process that does the scissor wipe in.
void MBScissorWipeIn(void) {
    omAddPrcObj(sMBScissorWipeInProc, 0x1002, 0, 0);
}

