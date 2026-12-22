#include "common.h"

// libultra alSndpDelete: remove the sound player.
void n_alSeqpDelete(ALPlayer *arg0) {
    alSynRemovePlayer(arg0);
}
