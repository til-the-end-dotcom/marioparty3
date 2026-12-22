#include "common.h"

#include "PR/n_libaudio.h"
#include "PR/synthInternals.h"

struct N_PVoice_s {
    /* 0x00 */ char unk00[0x88];
    /* 0x88 */ s32 offset;
};

extern N_ALSynth *D_800A2884_main;
ALParam *n_allocParam(void);
s32 n_alEnvmixerParam(void *filter, s32 paramID, void *param);
s32 n_timeToSamples(ALMicroTime t);

// Queue a volume change that ramps over t microseconds.
void n_alSynSetVol(N_ALVoice *v, s16 volume, ALMicroTime t) {
    ALParam *update;

    if (v->pvoice) {
        update = n_allocParam();
        if (!update) {
            return;
        }
        update->delta = D_800A2884_main->paramSamples + v->pvoice->offset;
        update->type = AL_FILTER_SET_VOLUME;
        update->data.i = volume;
        update->moredata.i = n_timeToSamples(t);
        update->next = 0;
        n_alEnvmixerParam(v->pvoice, AL_FILTER_ADD_UPDATE, update);
    }
}
