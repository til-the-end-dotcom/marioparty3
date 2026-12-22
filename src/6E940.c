#include "common.h"
#include "PR/sndp.h"

// Choose which sound the other sound player calls act on.
void n_alSndpSetSound(s16 id) {
    D_800A2884_main->sndp->target = id;
}
