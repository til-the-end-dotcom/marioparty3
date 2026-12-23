// libultra audio: the sound player, which plays sound effects.

#include "common.h"
#include "PR/sndp.h"

#define AL_SNDP_PLAY_EVT 0
#define AL_SNDP_STOP_EVT 1
#define AL_SNDP_PAN_EVT 2
#define AL_SNDP_VOL_EVT 3
#define AL_SNDP_PITCH_EVT 4
#define AL_SNDP_DECAY_EVT 6
#define AL_SNDP_END_EVT 7
#define AL_SNDP_FX_EVT 8

typedef struct UnkSndpEvent6DFD0 {
    /* 0x00 */ s16 type;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ ALSoundState *state;
    /* 0x08 */ union {
        ALPan pan;
        s16 vol;
        f32 pitch;
        u8 fxMix;
        char unk08[8];
    } data;
} UnkSndpEvent6DFD0; // size: 0x10

s32 n_alSynAllocVoice(ALVoice *voice, ALVoiceConfig *vc);
void n_alSynStartVoice(ALVoice *voice, ALWaveTable *w);
void n_alSynSetPan(ALVoice *voice, u8 pan);
void n_alSynSetVol(ALVoice *voice, s16 vol, ALMicroTime t);
void n_alSynSetPitch(ALVoice *voice, f32 pitch);
void n_alSynSetFXMix(ALVoice *voice, u8 fxmix);
void n_alSynStopVoice(ALVoice *voice);
void n_alSynFreeVoice(ALVoice *voice);
void n_removeEvents(ALEventQueue *evtq, void *state);
s32 n_DivS32ByF32(s32 i, f32 f);

void n_handleEvent(ALEvent *event);
ALMicroTime n_alEvtqNextEvent(ALEventQueue *evtq, ALEvent *evt);

void n_alEvtqNew(ALEventQueue *evtq, ALEventListItem *items, s32 itemCount);
void n_alSynAddSndPlayer(ALPlayer *client);
void *alHeapDBAlloc(u8 *file, s32 line, ALHeap *hp, s32 num, s32 size);
ALMicroTime n_sndpVoiceHandler(ALSndPlayer *sndp);

// libultra alSndpNew: set up the sound player.
void n_alSndpNew(ALSndPlayer *sndp, ALSndpConfig *c) {
    u8 *ptr;
    ALEvent evt;
    u32 i;
    ALSoundState *sState;

    sndp->maxSounds = c->maxSounds;
    sndp->target = -1;
    sndp->frameTime = AL_USEC_PER_FRAME;
    ptr = alHeapDBAlloc(0, 0, c->heap, 1, c->maxSounds * sizeof(ALSoundState));
    sndp->sndState = ptr;
    sState = (ALSoundState *)ptr;
    for (i = 0; i < c->maxSounds; i++) {
        sState[i].sound = 0;
    }
    n_alEvtqNew(&sndp->evtq, alHeapDBAlloc(0, 0, c->heap, 1, c->maxEvents * sizeof(ALEventListItem)), c->maxEvents);
    sndp->node.next = NULL;
    sndp->node.handler = (ALVoiceHandler)n_sndpVoiceHandler;
    sndp->node.clientData = sndp;
    n_alSynAddSndPlayer(&sndp->node);
    evt.type = 5;
    alEvtqPostEvent(&sndp->evtq, &evt, sndp->frameTime);
    sndp->nextDelta = n_alEvtqNextEvent(&sndp->evtq, &sndp->nextEvent);
}

// libultra _sndpVoiceHandler: handle due events and return the time to the next.
ALMicroTime n_sndpVoiceHandler(ALSndPlayer *sndp) {
    UnkSndpEvent6DFD0 evt;

    do {
        switch (sndp->nextEvent.type) {
            case 5:
                evt.type = 5;
                evt.state = (void *)-1;
                alEvtqPostEvent(&sndp->evtq, (ALEvent *)&evt, sndp->frameTime);
                break;
            default:
                n_handleEvent(&sndp->nextEvent);
                break;
        }
        sndp->nextDelta = n_alEvtqNextEvent(&sndp->evtq, &sndp->nextEvent);
    } while (sndp->nextDelta == 0);
    sndp->curTime += sndp->nextDelta;
    return sndp->nextDelta;
}

// libultra _handleEvent: act on one sound player event.
void n_handleEvent(ALEvent *msg) {
    UnkSndpEvent6DFD0 *event = (UnkSndpEvent6DFD0 *)msg;
    ALSndPlayer *sndp = D_800A2884_main->sndp;
    ALVoiceConfig vc;
    UnkSndpEvent6DFD0 evt;
    ALSound *snd;
    ALSoundState *state;
    ALMicroTime delta;
    s16 vol;
    s16 tmp;
    ALPan pan;
    s32 decayVol;
    f32 pitch;

    state = event->state;
    snd = state->sound;

    switch (event->type) {
        case AL_SNDP_PLAY_EVT:
            if (state->state != 0 || !snd) {
                return;
            }
            vc.fxBus = 0;
            vc.priority = state->priority;
            vc.unityPitch = 0;
            n_alSynAllocVoice(&state->voice, &vc);
            vol = snd->envelope->attackVolume * state->vol / AL_VOL_FULL;
            tmp = state->pan - AL_PAN_CENTER + snd->samplePan;
            tmp = MAX(tmp, 0);
            pan = MIN(tmp, 127);
            pitch = state->pitch;
            delta = n_DivS32ByF32(snd->envelope->attackTime, pitch);
            n_alSynStartVoice(&state->voice, snd->wavetable);
            state->state = 1;
            n_alSynSetPan(&state->voice, pan);
            n_alSynSetVol(&state->voice, vol, delta);
            n_alSynSetPitch(&state->voice, pitch);
            n_alSynSetFXMix(&state->voice, state->fxMix);
            evt.type = AL_SNDP_DECAY_EVT;
            evt.state = state;
            delta = n_DivS32ByF32(snd->envelope->attackTime, state->pitch);
            alEvtqPostEvent(&sndp->evtq, (ALEvent *)&evt, delta);
            break;
        case AL_SNDP_STOP_EVT:
            if (state->state != 1 || !snd) {
                return;
            }
            delta = n_DivS32ByF32(snd->envelope->releaseTime, state->pitch);
            n_alSynSetVol(&state->voice, 0, delta);
            if (delta) {
                evt.type = AL_SNDP_END_EVT;
                evt.state = state;
                alEvtqPostEvent(&sndp->evtq, (ALEvent *)&evt, delta);
                state->state = 2;
            } else {
                n_alSynStopVoice(&state->voice);
                n_alSynFreeVoice(&state->voice);
                n_removeEvents(&sndp->evtq, state);
                state->state = 0;
            }
            break;
        case AL_SNDP_PAN_EVT:
            state->pan = event->data.pan;
            if (state->state == 1 && snd) {
                tmp = state->pan - AL_PAN_CENTER + snd->samplePan;
                tmp = MAX(tmp, 0);
                pan = MIN(tmp, 127);
                n_alSynSetPan(&state->voice, pan);
            }
            break;
        case AL_SNDP_PITCH_EVT:
            state->pitch = event->data.pitch;
            if (state->pitch < 0.0001) {
                state->pitch = 0.0001f;
            }
            if (state->state == 1) {
                n_alSynSetPitch(&state->voice, state->pitch);
            }
            break;
        case AL_SNDP_FX_EVT:
            state->fxMix = event->data.fxMix;
            if (state->state == 1) {
                n_alSynSetFXMix(&state->voice, state->fxMix);
            }
            break;
        case AL_SNDP_VOL_EVT:
            state->vol = event->data.vol;
            if (state->state == 1 && snd) {
                decayVol = snd->envelope->decayVolume * state->vol / AL_VOL_FULL;
                n_alSynSetVol(&state->voice, decayVol, 1000);
            }
            break;
        case AL_SNDP_DECAY_EVT:
            if (snd->envelope->decayTime != -1) {
                decayVol = snd->envelope->decayVolume * state->vol / AL_VOL_FULL;
                delta = n_DivS32ByF32(snd->envelope->decayTime, state->pitch);
                n_alSynSetVol(&state->voice, decayVol, delta);
                evt.type = AL_SNDP_STOP_EVT;
                evt.state = state;
                alEvtqPostEvent(&sndp->evtq, (ALEvent *)&evt, delta);
            }
            break;
        case AL_SNDP_END_EVT:
            n_alSynStopVoice(&state->voice);
            n_alSynFreeVoice(&state->voice);
            n_removeEvents(&sndp->evtq, state);
            state->state = 0;
            break;
    }
}

// libultra _removeEvents: drop the queued events of one sound.
void n_removeEvents(ALEventQueue *evtq, void *state) {
    ALLink *thisNode;
    ALLink *nextNode;
    ALEventListItem *thisItem;
    ALEventListItem *nextItem;
    UnkSndpEvent6DFD0 *thisEvent;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    thisNode = evtq->allocList.next;
    while (thisNode != 0) {
        nextNode = thisNode->next;
        thisItem = (ALEventListItem *)thisNode;
        nextItem = (ALEventListItem *)nextNode;
        thisEvent = (UnkSndpEvent6DFD0 *)&thisItem->evt;
        if (thisEvent->state == state) {
            if (nextItem) {
                nextItem->delta += thisItem->delta;
            }
            alUnlink(thisNode);
            alLink(thisNode, &evtq->freeList);
        }
        thisNode = nextNode;
    }
    osSetIntMask(mask);
}

// libultra _DivS32ByF32: divide a time by a pitch, capped at the largest int.
s32 n_DivS32ByF32(s32 i, f32 f) {
    f64 rd;
    int ri;

    rd = i / f;
    if (rd > 2147483647) {
        ri = 2147483647;
    } else {
        ri = rd;
    }
    return ri;
}
