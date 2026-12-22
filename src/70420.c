#include "common.h"

typedef struct UnkSynth70420 {
    /* 0x00 */ char unk00[0x54];
    /* 0x54 */ s32 sv_dramout;
} UnkSynth70420;

extern UnkSynth70420 *D_800A2884_main;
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
        _a->words.w1 = D_800A2884_main->sv_dramout;
    }
    return ptr;
}
