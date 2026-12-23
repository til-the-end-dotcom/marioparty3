#include "common.h"

#include "PR/n_libaudio.h"
#include "PR/synthInternals.h"

struct N_PVoice_s {
    /* 0x00 */ char unk00[0x88];
    /* 0x88 */ s32 offset;
};

extern N_ALSynth *n_syn;
extern u8 SndMonoF;
ALParam *n_allocParam(void);
s32 n_alEnvmixerParam(void *filter, s32 paramID, void *param);

// libultra audio: queues a pan change for a voice. Always centered in mono.
void n_alSynSetPan(N_ALVoice *v, u8 pan) {
    ALParam *update;

    if (v->pvoice) {
        update = n_allocParam();
        if (!update) {
            return;
        }
        update->delta = n_syn->paramSamples + v->pvoice->offset;
        update->type = AL_FILTER_SET_PAN;
        if (SndMonoF & 1) {
            update->data.i = AL_PAN_CENTER;
        } else {
            update->data.i = pan;
        }
        update->next = 0;
        n_alEnvmixerParam(v->pvoice, AL_FILTER_ADD_UPDATE, update);
    }
}
