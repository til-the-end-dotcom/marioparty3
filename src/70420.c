#include "common.h"

typedef struct N_ALSynthDramOutView {
    /* 0x00 */ char unk00[0x54];
    /* 0x54 */ s32 sv_dramout;
} N_ALSynthDramOutView;

extern N_ALSynthDramOutView *n_syn;
Acmd *n_alMainBusPull(s32 sampleOffset, Acmd *p);

// libultra alSavePull: interleave the mix and save it to RDRAM.
Acmd *n_alSavePull(s32 sampleOffset, Acmd *p) {
    Acmd *ptr = n_alMainBusPull(sampleOffset, p);

    {
        Acmd *_a = (Acmd *)ptr++;

        _a->words.w0 = _SHIFTL(A_INTERLEAVE, 24, 8);
    }
    {
        Acmd *_a = (Acmd *)ptr++;

        _a->words.w0 = _SHIFTL(A_SAVEBUFF, 24, 8) | _SHIFTL(0x2E0, 12, 12) | _SHIFTL(0, 0, 12);
        _a->words.w1 = n_syn->sv_dramout;
    }
    return ptr;
}
