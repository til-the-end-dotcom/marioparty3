#ifndef BOARDCALL_H
#define BOARDCALL_H

// boardcall: the small overlay that leads into a board. It steps through the overlays listed by
// MBOvlCallInit (in the shared board code) and ends by entering the board itself.

#include "common.h"

// Data

// Functions
void BoardCall_Start(void);
void BoardCall_Next(void);
void BoardCall_Leave(void);

#endif
