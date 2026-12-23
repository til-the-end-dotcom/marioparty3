#include "common.h"
#include "PR/sndp.h"

// Set a sound's voice priority.
void n_alSndpSetPriority(s16 id, u8 priority) {
    ALSoundState *sState = n_syn->sndp->sndState;

    sState[id].priority = priority;
}
