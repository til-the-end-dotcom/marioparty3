#include "common.h"

// libultra alSeqpDelete: remove the sequence player.
void n_alSeqpDelete(ALPlayer *arg0) {
    alSynRemovePlayer(arg0);
}
