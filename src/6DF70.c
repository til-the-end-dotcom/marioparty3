#include "common.h"

typedef struct UnkSyn6DF70 {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ ALPlayer *unk0C;
} UnkSyn6DF70;

extern UnkSyn6DF70 *n_syn;

// libultra audio: removes the sound player from the synthesizer.
void n_alSndpDelete(void) {
    alSynRemovePlayer(n_syn->unk0C);
}
