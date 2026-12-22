#include "common.h"
#include "PR/sndp.h"

// // Choose which sound the other sound player calls act on.
void func_8006DD40_main(s16 id) {
    D_800A2884_main->sndp->target = id;
}
