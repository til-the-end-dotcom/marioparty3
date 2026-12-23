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
s32 n_timeToSamples(ALMicroTime t);

// libultra alSynStartVoiceParams: start a voice with its pitch, volume, pan and effect mix.
// Pan is forced to the center when bit 0 of SndMonoF is set.
void n_alSynStartVoiceParams(N_ALVoice *v, ALWaveTable *w, f32 pitch, s16 vol, ALPan pan, u8 fxmix, ALMicroTime t) {
    ALStartParamAlt *update;

    if (v->pvoice) {
        update = (ALStartParamAlt *)n_allocParam();
        if (!update) {
            return;
        }
        if ((s8)fxmix < 0) {
            fxmix = -fxmix;
        }
        update->delta = n_syn->paramSamples + v->pvoice->offset;
        update->next = 0;
        update->type = AL_FILTER_START_VOICE_ALT;
        update->unity = v->unityPitch;
        if (SndMonoF & 1) {
            update->pan = AL_PAN_CENTER;
        } else {
            update->pan = pan;
        }
        update->volume = vol;
        update->fxMix = fxmix;
        update->pitch = pitch;
        update->samples = n_timeToSamples(t);
        update->wave = w;
        n_alEnvmixerParam(v->pvoice, AL_FILTER_ADD_UPDATE, update);
    }
}
