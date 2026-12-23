#include "common.h"

#include "PR/n_libaudio.h"
#include "PR/synthInternals.h"

struct N_PVoice_s {
    /* 0x00 */ char unk00[0x88];
    /* 0x88 */ s32 offset;
};

extern N_ALSynth *n_syn;
ALParam *n_allocParam(void);
s32 n_alEnvmixerParam(void *filter, s32 paramID, void *param);

// libultra alSynSetFXMix: set the effect mix of a voice.
void n_alSynSetFXMix(N_ALVoice *v, u8 fxmix) {
    ALParam *update;

    if (v->pvoice) {
        update = n_allocParam();
        if (!update) {
            return;
        }
        update->delta = n_syn->paramSamples + v->pvoice->offset;
        update->type = AL_FILTER_SET_FXAMT;
        if (fxmix > 127) {
            fxmix = 127;
        }
        update->data.i = fxmix;
        update->next = 0;
        n_alEnvmixerParam(v->pvoice, AL_FILTER_ADD_UPDATE, update);
    }
}
