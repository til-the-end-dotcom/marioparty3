#include "common.h"
#include "PR/sndp.h"

// libultra alSynDelete: forget the voice and player lists.
void n_alSynDelete(void) {
    n_syn->head = NULL;
    n_syn->unk_04 = NULL;
    n_syn->unk_08 = NULL;
    n_syn->sndp = NULL;
}
