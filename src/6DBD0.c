#include "common.h"

// libultra alSndpDelete: remove the sound player.
void func_8006CFD0_main(ALPlayer *arg0) {
    alSynRemovePlayer(arg0);
}
