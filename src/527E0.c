#include "common.h"

// The sound effect player (a copy of libaudio's sound player with its own event queue).

typedef struct {
    /* 0x00 */ s16 type;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ void *state;
    /* 0x08 */ union {
        ALPan pan;
        s16 vol;
        f32 pitch;
        u8 fxMix;
        char unk08[8];
    } data;
} UnkSndpEvent;

typedef struct {
    /* 0x00 */ ALVoice voice;
    /* 0x1C */ ALSound *sound;
    /* 0x20 */ s16 priority;
    /* 0x24 */ f32 pitch;
    /* 0x28 */ s32 state;
    /* 0x2C */ s16 vol;
    /* 0x2E */ ALPan pan;
    /* 0x2F */ u8 fxMix;
} UnkSndState; // size 0x30

#define AL_SNDP_PLAY_EVT 0
#define AL_SNDP_STOP_EVT 1
#define AL_SNDP_PAN_EVT 2
#define AL_SNDP_VOL_EVT 3
#define AL_SNDP_PITCH_EVT 4
#define AL_SNDP_DECAY_EVT 6
#define AL_SNDP_END_EVT 7
#define AL_SNDP_FX_EVT 8

typedef struct {
    /* 0x00 */ s32 maxSounds;
    /* 0x04 */ s32 maxEvents;
    /* 0x08 */ ALHeap *heap;
} UnkSndpConfig;

typedef struct {
    /* 0x00 */ ALPlayer node;
    /* 0x14 */ ALEventQueue evtq;
    /* 0x28 */ UnkSndpEvent nextEvent;
    /* 0x38 */ ALSynth *drvr;
    /* 0x3C */ s32 target;
    /* 0x40 */ UnkSndState *sndState;
    /* 0x44 */ s32 maxSounds;
    /* 0x48 */ s32 frameTime;
    /* 0x4C */ s32 nextDelta;
    /* 0x50 */ s32 curTime;
} UnkSndPlayer;

typedef struct {
    /* 0x00 */ ALLink node;
    /* 0x08 */ s32 delta;
    /* 0x0C */ UnkSndpEvent evt;
} UnkSndpEventListItem;

void HuSndpHandleEvent(UnkSndPlayer *, UnkSndpEvent *);
void HuSndpRemoveEvents(ALEventQueue *evtq, void *state);
s32 HuSndpDivTime(s32 a, f32 b);
s32 alSynAllocVoice(ALSynth *drvr, ALVoice *voice, ALVoiceConfig *vc);
void alSynFreeVoice(ALSynth *drvr, ALVoice *voice);
void alSynStopVoice(ALSynth *synth, ALVoice *v);
void alSynStartVoice(ALSynth *synth, ALVoice *v, ALWaveTable *table);
void alSynSetPitch(ALSynth *synth, ALVoice *v, f32 pitch);
void alSynSetVol(ALSynth *synth, ALVoice *v, s16 volume, ALMicroTime t);
void alSynSetFXMix(ALSynth *synth, ALVoice *v, u8 fxmix);
void alSynSetPan(ALSynth *synth, ALVoice *v, u8 pan);

s32 HuSndpVoiceHandler(UnkSndPlayer *sndp);
void *alHeapDBAlloc(u8 *file, s32 line, ALHeap *hp, s32 num, s32 size);

// Allocate the sound states and event queue, and add the player to the synthesizer.
void HuSndpNew(UnkSndPlayer *sndp, UnkSndpConfig *c) {
    u8 *ptr;
    UnkSndpEvent evt;
    u32 i;

    sndp->maxSounds = c->maxSounds;
    sndp->target = -1;
    sndp->frameTime = 16000;
    ptr = alHeapDBAlloc(0, 0, c->heap, 1, c->maxSounds * sizeof(UnkSndState));
    sndp->sndState = (UnkSndState *)ptr;
    for (i = 0; i < c->maxSounds; i++) {
        ((UnkSndState *)ptr)[i].sound = 0;
    }

    ptr = alHeapDBAlloc(0, 0, c->heap, 1, c->maxEvents * sizeof(UnkSndpEventListItem));
    alEvtqNew(&sndp->evtq, (ALEventListItem *)ptr, c->maxEvents);

    sndp->drvr = &alGlobals->drvr;
    sndp->node.next = NULL;
    sndp->node.handler = (ALVoiceHandler)HuSndpVoiceHandler;
    sndp->node.clientData = sndp;
    alSynAddPlayer(sndp->drvr, &sndp->node);

    evt.type = 5;
    func_800758C4_main(&sndp->evtq, (ALEvent *)&evt, sndp->frameTime);
    sndp->nextDelta = alEvtqNextEvent(&sndp->evtq, (ALEvent *)&sndp->nextEvent);
}

// Player callback: handle all events that are due and return the time until the next one.
s32 HuSndpVoiceHandler(UnkSndPlayer *sndp) {
    UnkSndpEvent evt;

    do {
        switch (sndp->nextEvent.type) {
            case 5:
                evt.type = 5;
                evt.state = (void *)-1;
                func_800758C4_main(&sndp->evtq, (ALEvent *)&evt, sndp->frameTime);
                break;
            default:
                HuSndpHandleEvent(sndp, &sndp->nextEvent);
                break;
        }
        sndp->nextDelta = alEvtqNextEvent(&sndp->evtq, (ALEvent *)&sndp->nextEvent);
    } while (sndp->nextDelta == 0);
    sndp->curTime += sndp->nextDelta;
    return sndp->nextDelta;
}

// Carry out one sound event (play, stop, pan, volume, pitch, effect mix, decay, end).
void HuSndpHandleEvent(UnkSndPlayer *sndp, UnkSndpEvent *event) {
    ALVoiceConfig vc;
    UnkSndpEvent evt;
    UnkSndState *state;
    ALSound *sound;
    ALVoice *voice;
    s16 vol;
    s16 tmp;
    u8 pan;
    s32 decayVol;
    f32 pitch;
    s32 delta;

    state = event->state;
    sound = state->sound;
    switch (event->type) {
        case AL_SNDP_PLAY_EVT:
            voice = &state->voice;
            if (state->state != 0 || sound == NULL) {
                break;
            }
            vc.fxBus = 0;
            vc.priority = state->priority;
            vc.unityPitch = 0;
            alSynAllocVoice(sndp->drvr, &state->voice, &vc);
            vol = sound->envelope->attackVolume * state->vol / AL_VOL_FULL;
            tmp = state->pan - AL_PAN_CENTER + sound->samplePan;
            tmp = MAX(tmp, 0);
            pan = MIN(tmp, 127);
            pitch = state->pitch;
            delta = sound->envelope->attackTime;
            alSynStartVoice(sndp->drvr, voice, sound->wavetable);
            state->state = 1;
            alSynSetPan(sndp->drvr, voice, pan);
            alSynSetVol(sndp->drvr, voice, vol, delta);
            alSynSetPitch(sndp->drvr, voice, pitch);
            alSynSetFXMix(sndp->drvr, voice, state->fxMix);
            evt.type = AL_SNDP_DECAY_EVT;
            evt.state = state;
            delta = HuSndpDivTime(sound->envelope->attackTime, state->pitch);
            func_800758C4_main(&sndp->evtq, (ALEvent *)&evt, delta);
            break;
        case AL_SNDP_STOP_EVT:
            if (state->state != 1 || sound == NULL) {
                break;
            }
            delta = HuSndpDivTime(sound->envelope->releaseTime, state->pitch);
            alSynSetVol(sndp->drvr, &state->voice, 0, delta);
            if (delta != 0) {
                evt.type = AL_SNDP_END_EVT;
                evt.state = state;
                func_800758C4_main(&sndp->evtq, (ALEvent *)&evt, delta);
                state->state = 2;
            } else {
                alSynStopVoice(sndp->drvr, &state->voice);
                alSynFreeVoice(sndp->drvr, &state->voice);
                HuSndpRemoveEvents(&sndp->evtq, state);
                state->state = 0;
            }
            break;
        case AL_SNDP_PAN_EVT:
            state->pan = event->data.pan;
            if (state->state == 1 && sound != NULL) {
                tmp = state->pan - AL_PAN_CENTER + sound->samplePan;
                tmp = MAX(tmp, 0);
                pan = MIN(tmp, 127);
                alSynSetPan(sndp->drvr, &state->voice, pan);
            }
            break;
        case AL_SNDP_PITCH_EVT:
            state->pitch = event->data.pitch;
            if (state->pitch < 0.0001) {
                state->pitch = 0.0001f;
            }
            if (state->state == 1) {
                alSynSetPitch(sndp->drvr, &state->voice, state->pitch);
            }
            break;
        case AL_SNDP_FX_EVT:
            state->fxMix = event->data.fxMix;
            if (state->state == 1) {
                alSynSetFXMix(sndp->drvr, &state->voice, state->fxMix);
            }
            break;
        case AL_SNDP_VOL_EVT:
            state->vol = event->data.vol;
            if (state->state == 1 && sound != NULL) {
                decayVol = sound->envelope->decayVolume * state->vol / AL_VOL_FULL;
                alSynSetVol(sndp->drvr, &state->voice, decayVol, 1000);
            }
            break;
        case AL_SNDP_DECAY_EVT:
            if (sound->envelope->decayTime != -1) {
                decayVol = sound->envelope->decayVolume * state->vol / AL_VOL_FULL;
                delta = HuSndpDivTime(sound->envelope->decayTime, state->pitch);
                alSynSetVol(sndp->drvr, &state->voice, decayVol, delta);
                evt.type = AL_SNDP_STOP_EVT;
                evt.state = state;
                func_800758C4_main(&sndp->evtq, (ALEvent *)&evt, delta);
            }
            break;
        case AL_SNDP_END_EVT:
            alSynStopVoice(sndp->drvr, &state->voice);
            alSynFreeVoice(sndp->drvr, &state->voice);
            HuSndpRemoveEvents(&sndp->evtq, state);
            state->state = 0;
            break;
    }
}

// Drop every queued event that belongs to a sound state.
void HuSndpRemoveEvents(ALEventQueue *evtq, void *state) {
    ALLink *thisNode;
    ALLink *nextNode;
    UnkSndpEventListItem *thisItem;
    UnkSndpEventListItem *nextItem;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    thisNode = evtq->allocList.next;
    while (thisNode != NULL) {
        nextNode = thisNode->next;
        thisItem = (UnkSndpEventListItem *)thisNode;
        nextItem = (UnkSndpEventListItem *)nextNode;
        if (thisItem->evt.state == state) {
            if (nextItem != NULL) {
                nextItem->delta += thisItem->delta;
            }
            alUnlink(thisNode);
            alLink(thisNode, &evtq->freeList);
        }
        thisNode = nextNode;
    }
    osSetIntMask(mask);
}

// a / b, limited to the largest s32.
s32 HuSndpDivTime(s32 a, f32 b) {
    f64 d = (f32)a / b;
    s32 r;

    if (d > 2147483647.0) {
        r = 0x7FFFFFFF;
    } else {
        r = d;
    }
    return r;
}
