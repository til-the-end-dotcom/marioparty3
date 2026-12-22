#include "common.h"
#include "PR/sndp.h"

// libultra alSynDelete: forget the voice and player lists.
void n_alSynDelete(void) {
    D_800A2884_main->head = NULL;
    D_800A2884_main->unk_04 = NULL;
    D_800A2884_main->unk_08 = NULL;
    D_800A2884_main->sndp = NULL;
}
