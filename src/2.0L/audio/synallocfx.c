#include "common.h"
#include "PR/synthInternals.h"

void alFxNew(void *fx, ALSynConfig *c, ALHeap *hp);
s32 alFxParam(void *filter, s32 paramID, void *param);
s32 alMainBusParam(void *filter, s32 paramID, void *param);

ALFxRef *alSynAllocFX(ALSynth *s, s16 bus, ALSynConfig *c, ALHeap *hp) {
    alFxNew(&s->auxBus[bus].fx, c, hp);
    alFxParam(&s->auxBus[bus].fx, AL_FILTER_SET_SOURCE, &s->auxBus[bus]);
    alMainBusParam(s->mainBus, AL_FILTER_ADD_SOURCE, &s->auxBus[bus].fx);

    return (ALFxRef)(&s->auxBus[bus].fx);
}
