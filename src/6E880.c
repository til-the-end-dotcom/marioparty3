#include "common.h"

typedef struct N_ALSoundStateView {
    /* 0x00 */ char unk00[0x28];
    /* 0x28 */ s32 state;
    /* 0x2C */ char unk2C[4];
} N_ALSoundStateView;

typedef struct N_ALSndPlayerView {
    /* 0x00 */ char unk00[0x14];
    /* 0x14 */ ALEventQueue evtq;
    /* 0x28 */ char unk28[0x14];
    /* 0x3C */ s32 target;
    /* 0x40 */ N_ALSoundStateView *sndState;
} N_ALSndPlayerView;

typedef struct N_ALSynthSndpView {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ N_ALSndPlayerView *sndp;
} N_ALSynthSndpView;

typedef struct {
    s16 type;
    N_ALSoundStateView *state;
    s16 val;
} UnkSndEvt6E;

extern N_ALSynthSndpView *n_syn;

// libultra alSndpSetVol: set the volume of the selected sound.
void n_alSndpSetVol(s16 val) {
    UnkSndEvt6E evt;
    N_ALSndPlayerView *sndp = n_syn->sndp;
    N_ALSoundStateView *sState = sndp->sndState;

    evt.type = 3;
    evt.state = &sState[sndp->target];
    evt.val = val;
    alEvtqPostEvent(&sndp->evtq, (ALEvent *)&evt, 0);
}
