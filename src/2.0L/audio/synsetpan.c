#include "common.h"
#include "PR/synthInternals.h"

void alSynSetPan(ALSynth *synth, ALVoice *v, u8 pan) {
    ALParam *update;
    ALFilter *f;

    if (v->pvoice != NULL) {
        update = __allocParam();
        if (update != NULL) {
            update->delta = synth->paramSamples + v->pvoice->offset;
            update->type = AL_FILTER_SET_PAN;
            update->data.i = pan;
            update->next = NULL;
            f = v->pvoice->channelKnob;
            (*f->setParam)(f, AL_FILTER_ADD_UPDATE, update);
        }
    }
}
