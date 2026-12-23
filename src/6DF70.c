#include "common.h"

typedef struct N_ALSynthPlayerView {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ ALPlayer *unk0C;
} N_ALSynthPlayerView;

extern N_ALSynthPlayerView *n_syn;

// libultra audio: removes the sound player from the synthesizer.
void n_alSndpDelete(void) {
    alSynRemovePlayer(n_syn->unk0C);
}
