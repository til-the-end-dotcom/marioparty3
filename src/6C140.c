// libultra audio: resampling.

#include "common.h"

void n_alLoadParam(void);

typedef struct ResampleVoice {
    /* 0x00 */ char unk00[0x40];
    /* 0x40 */ void *rs_state;
    /* 0x44 */ f32 rs_ratio;
    /* 0x48 */ s32 rs_upitch;
    /* 0x4C */ f32 rs_delta;
    /* 0x50 */ s32 rs_first;
} ResampleVoice;

Acmd *n_alAdpcmPull(ResampleVoice *e, s16 *inp, s32 count, Acmd *p);

// libultra audio: builds the commands that resample one voice to the output rate.
Acmd *n_alResamplePull(ResampleVoice *e, s16 *outp, Acmd *p) {
    Acmd *ptr = p;
    s16 inp;
    s32 inCount;
    s32 incr;
    f32 finCount;

    inp = 0x170;
    if (e->rs_upitch) {
        ptr = n_alAdpcmPull(e, &inp, 184, p);
        {
            Acmd *_a = ptr++;
            _a->words.w0 = _SHIFTL(0xA, 24, 8) | _SHIFTL(inp, 0, 24);
            _a->words.w1 = _SHIFTL(*outp, 16, 16) | _SHIFTL(184 << 1, 0, 16);
        }
    } else {
        if (e->rs_ratio > 1.99996) {
            e->rs_ratio = 1.99996f;
        }
        e->rs_ratio = (s32)(e->rs_ratio * 32768.0f);
        e->rs_ratio = e->rs_ratio / 32768.0f;
        finCount = e->rs_delta + (e->rs_ratio * 184.0f);
        inCount = (s32)finCount;
        e->rs_delta = finCount - (f32)inCount;
        ptr = n_alAdpcmPull(e, &inp, inCount, p);
        incr = (s32)(e->rs_ratio * 32768.0f);
        {
            Acmd *_a = ptr++;
            _a->words.w0 = _SHIFTL(5, 24, 8) | _SHIFTL(osVirtualToPhysical(e->rs_state), 0, 24);
            _a->words.w1 = _SHIFTL(e->rs_first, 30, 2) | _SHIFTL(incr, 14, 16) | _SHIFTL(inp, 2, 12);
        }
        e->rs_first = 0;
    }
    return ptr;
}

// Calls n_alLoadParam and returns 0.
s32 func_8006B6FC_main(void) {
    n_alLoadParam();
    return 0;
}
