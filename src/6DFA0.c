#include "common.h"
#include "PR/sndp.h"

// State of the current sound.
s32 n_alSndpGetState(void) {
    ALSndPlayer *sndp = D_800A2884_main->sndp;

    return ((ALSoundState *)sndp->sndState)[sndp->target].state;
}
