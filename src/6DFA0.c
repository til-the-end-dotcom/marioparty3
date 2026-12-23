#include "common.h"
#include "PR/sndp.h"

// State of the current sound.
s32 n_alSndpGetState(void) {
    ALSndPlayer *sndp = n_syn->sndp;

    return ((ALSoundState *)sndp->sndState)[sndp->target].state;
}
