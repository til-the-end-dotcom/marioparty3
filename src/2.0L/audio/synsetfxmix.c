#include "common.h"
#include "PR/synthInternals.h"

// libultra alSynSetFXMix.
void alSynSetFXMix(ALSynth *synth, ALVoice *v, u8 fxmix) {
    ALParam *update;
    ALFilter *f;

    if (v->pvoice != NULL) {
        update = __allocParam();
        if (update != NULL) {
            update->delta = synth->paramSamples + v->pvoice->offset;
            update->type = AL_FILTER_SET_FXAMT;
            if (fxmix > 127) {
                fxmix = 127;
            }
            update->data.i = fxmix;
            update->next = NULL;
            f = v->pvoice->channelKnob;
            (*f->setParam)(f, AL_FILTER_ADD_UPDATE, update);
        }
    }
}
