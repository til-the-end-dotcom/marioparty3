#include "common.h"
#include "ovl_81.h"

void sMBDScissorWipeOutProc(void);

void sMBDScissorWipeInProc(void);

extern f32 mbdBannerX;

extern RectF mbdScissorRect;

// Show the whole board view.
void MBDScissorFullSet(void) {
    mbdScissorRect.x1 = 16.0f;
    mbdScissorRect.y1 = 12.0f;
    mbdScissorRect.x2 = 304.0f;
    mbdScissorRect.y2 = 228.0f;
    CameraScissorSet(0, &mbdScissorRect);
}

// Shrink the view to zero width, hiding the board.
void MBDScissorClosedSet(void) {
    mbdScissorRect.x1 = 16.0f;
    mbdScissorRect.y1 = 12.0f;
    mbdScissorRect.x2 = 16.0f;
    mbdScissorRect.y2 = 228.0f;
    CameraScissorSet(0, &mbdScissorRect);
}

// Move the left edge to the right over 9 frames until nothing is visible.
void sMBDScissorWipeOutProc(void) {
    s32 i;

    mbdScissorRect.x1 = 16.0f;
    mbdScissorRect.x2 = 304.0f;

    for (i = 0; i < 9; i++) {
        HuPrcVSleep();
        mbdScissorRect.x1 += 32.0f;
        CameraScissorSet(0, &mbdScissorRect);
    }
    omDelPrcObj(NULL);
}

// Start wiping the board view out.
void MBDScissorWipeOutStart(void) {
    omAddPrcObj(sMBDScissorWipeOutProc, 4098, 0, 0);
}

// Move the right edge out over 9 frames until the whole view is visible.
void sMBDScissorWipeInProc(void) {
    s32 i;

    mbdScissorRect.x1 = 16.0f;
    mbdScissorRect.x2 = 16.0f;

    for (i = 0; i < 9; i++) {
        HuPrcVSleep();
        mbdScissorRect.x2 += 32.0f;
        CameraScissorSet(0, &mbdScissorRect);
    }

    omDelPrcObj(NULL);
}

// Start wiping the board view back in.
void MBDScissorWipeInStart(void) {
    omAddPrcObj(sMBDScissorWipeInProc, 4098, 0, 0);
}

// Return 1 when the view is fully wiped back in (mbdBannerX is mbdScissorRect.x2).
s32 MBDScissorWipeInCheck(void) {
    if (mbdBannerX == 304.0f) {
        return 1;
    }
    return 0;
}
