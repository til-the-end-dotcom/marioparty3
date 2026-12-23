// libultra audio: the sequence player, which plays MIDI music.

#include "common.h"
#include "PR/n_libaudio.h"

typedef struct UnkStruct_8006CF20_18 {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ f32 unk08;
} UnkStruct_8006CF20_18;

typedef struct UnkStruct_8006CF20 {
    /* 0x00 */ char unk00[0x18];
    /* 0x18 */ UnkStruct_8006CF20_18 *unk18;
    /* 0x1C */ char unk1C[8];
    /* 0x24 */ s32 unk24;
} UnkStruct_8006CF20;

extern ALSynth *D_800A2884_main;
void *alHeapDBAlloc(u8 *file, s32 line, ALHeap *hp, s32 num, s32 size);
void n_initChanState(ALSeqPlayer *seqp);
void n_alSynAddSeqPlayer(ALPlayer *client);
ALMicroTime n_CSPVoiceHandler(void *node);

// Set up a sequence player and add it to the synthesizer.
void n_alCSPNew(N_ALCSPlayer *seqp, ALSeqpConfig *c) {
    s32 i;
    ALEventListItem *items;
    ALVoiceState *vs;
    ALVoiceState *voices;
    ALHeap *hp = c->heap;

    seqp->bank = 0;
    seqp->target = NULL;
    seqp->drvr = D_800A2884_main;
    seqp->chanMask = 0xFF;
    seqp->uspt = 488;
    seqp->nextDelta = 0;
    seqp->state = AL_STOPPED;
    seqp->vol = 0x7FFF;
    seqp->debugFlags = c->debugFlags;
    seqp->frameTime = AL_USEC_PER_FRAME;
    seqp->curTime = 0;
    seqp->initOsc = c->initOsc;
    seqp->updateOsc = c->updateOsc;
    seqp->stopOsc = c->stopOsc;
    seqp->nextEvent.type = AL_SEQP_API_EVT;
    seqp->maxChannels = c->maxChannels;
    seqp->chanState = alHeapDBAlloc(0, 0, hp, c->maxChannels, sizeof(ALChanState));
    n_initChanState(seqp);
    voices = alHeapDBAlloc(0, 0, hp, c->maxVoices, sizeof(ALVoiceState));
    seqp->vFreeList = 0;
    for (i = 0; i < c->maxVoices; i++) {
        vs = &voices[i];
        vs->next = seqp->vFreeList;
        seqp->vFreeList = vs;
    }
    seqp->vAllocHead = 0;
    seqp->vAllocTail = 0;
    items = alHeapDBAlloc(0, 0, hp, c->maxEvents, sizeof(ALEventListItem));
    n_alEvtqNew(&seqp->evtq, items, c->maxEvents);
    seqp->node.next = 0;
    seqp->node.handler = n_CSPVoiceHandler;
    seqp->node.clientData = seqp;
    n_alSynAddSeqPlayer((ALPlayer *)seqp);
}

#include "PR/n_libaudio.h"

void n_CSPHandleNextSeqEvent(N_ALCSPlayer *seqp);
void n_CSPHandleMIDIMsg(N_ALCSPlayer *seqp, N_ALEvent *evt);
void n_CSPHandleMetaMsg(N_ALCSPlayer *seqp, N_ALEvent *evt);
void n_CSPSetUsptFromTempo(N_ALCSPlayer *seqp, f32 tempo);
void n_CSPPostNextSeqEvent(N_ALCSPlayer *seqp);
void n_alSynStopVoice(N_ALVoice *voice);
void n_alSynFreeVoice(N_ALVoice *voice);
void n_seqpStopOsc(N_ALCSPlayer *seqp, N_ALVoiceState *vs);
void n_unmapVoice(N_ALCSPlayer *seqp, N_ALVoice *voice);
s16 n_vsVol(N_ALVoiceState *vs, N_ALCSPlayer *seqp);
ALMicroTime n_vsDelta(N_ALVoiceState *vs, ALMicroTime t);
void n_alSynSetVol(N_ALVoice *voice, s16 vol, ALMicroTime delta);
void n_alSynSetPitch(N_ALVoice *voice, f32 pitch);
char n_voiceNeedsNoteKill(N_ALCSPlayer *seqp, N_ALVoice *voice, ALMicroTime t);
void n_seqpReleaseVoice(N_ALCSPlayer *seqp, N_ALVoice *voice, ALMicroTime t);
void n_initFromBank(N_ALCSPlayer *seqp, ALBank *bank);

// Player callback: handle the events that are due and return the time until the next one.
ALMicroTime n_CSPVoiceHandler(void *node) {
    N_ALCSPlayer *seqp = (N_ALCSPlayer *)node;
    N_ALEvent evt;
    N_ALVoice *voice;
    ALMicroTime delta;
    N_ALVoiceState *vs;
    void *oscState;
    f32 oscValue;
    u8 chan;

    do {
        switch (seqp->nextEvent.type) {
            case AL_SEQ_REF_EVT:
                n_CSPHandleNextSeqEvent(seqp);
                break;

            case AL_SEQP_API_EVT:
                evt.type = AL_SEQP_API_EVT;
                alEvtqPostEvent(&seqp->evtq, (ALEvent *)&evt, seqp->frameTime);
                break;

            case AL_NOTE_END_EVT:
                voice = seqp->nextEvent.msg.note.voice;
                n_alSynStopVoice(voice);
                n_alSynFreeVoice(voice);
                vs = voice->clientPrivate;
                if (vs->flags) {
                    n_seqpStopOsc(seqp, vs);
                }
                n_unmapVoice(seqp, voice);
                break;

            case AL_SEQP_ENV_EVT:
                voice = seqp->nextEvent.msg.vol.voice;
                vs = voice->clientPrivate;
                if (vs->envPhase == AL_PHASE_ATTACK) {
                    vs->envPhase = AL_PHASE_DECAY;
                }
                delta = seqp->nextEvent.msg.vol.delta;
                vs->envEndTime = seqp->curTime + delta;
                vs->envGain = seqp->nextEvent.msg.vol.vol;
                n_alSynSetVol(voice, n_vsVol(vs, seqp), delta);
                break;

            case AL_TREM_OSC_EVT:
                vs = seqp->nextEvent.msg.osc.vs;
                oscState = seqp->nextEvent.msg.osc.oscState;
                delta = (*seqp->updateOsc)(oscState, &oscValue);
                vs->tremelo = (u8)oscValue;
                n_alSynSetVol(&vs->voice, n_vsVol(vs, seqp), n_vsDelta(vs, seqp->curTime));
                evt.type = AL_TREM_OSC_EVT;
                evt.msg.osc.vs = vs;
                evt.msg.osc.oscState = oscState;
                alEvtqPostEvent(&seqp->evtq, (ALEvent *)&evt, delta);
                break;

            case AL_VIB_OSC_EVT:
                vs = seqp->nextEvent.msg.osc.vs;
                oscState = seqp->nextEvent.msg.osc.oscState;
                chan = seqp->nextEvent.msg.osc.chan;
                delta = (*seqp->updateOsc)(oscState, &oscValue);
                vs->vibrato = oscValue;
                n_alSynSetPitch(&vs->voice, vs->pitch * vs->vibrato * seqp->chanState[chan].pitchBend);
                evt.type = AL_VIB_OSC_EVT;
                evt.msg.osc.vs = vs;
                evt.msg.osc.oscState = oscState;
                evt.msg.osc.chan = chan;
                alEvtqPostEvent(&seqp->evtq, (ALEvent *)&evt, delta);
                break;

            case AL_SEQP_MIDI_EVT:
            case AL_CSP_NOTEOFF_EVT:
                n_CSPHandleMIDIMsg(seqp, &seqp->nextEvent);
                break;

            case AL_SEQP_META_EVT:
                n_CSPHandleMetaMsg(seqp, &seqp->nextEvent);
                break;

            case AL_SEQP_VOL_EVT:
                seqp->vol = seqp->nextEvent.msg.spvol.vol;
                for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
                    n_alSynSetVol(&vs->voice, n_vsVol(vs, seqp), n_vsDelta(vs, seqp->curTime));
                }
                break;

            case AL_SEQP_PLAY_EVT:
                if (seqp->state != AL_PLAYING) {
                    seqp->state = AL_PLAYING;
                    n_CSPPostNextSeqEvent(seqp);
                }
                break;

            case AL_SEQP_STOP_EVT:
                if (seqp->state == AL_STOPPING) {
                    for (vs = seqp->vAllocHead; vs != NULL; vs = seqp->vAllocHead) {
                        voice = &vs->voice;
                        n_alSynStopVoice(voice);
                        n_alSynFreeVoice(voice);
                        if (vs->flags) {
                            n_seqpStopOsc(seqp, vs);
                        }
                        n_unmapVoice(seqp, voice);
                    }
                    seqp->state = AL_STOPPED;
                }
                break;

            case AL_SEQP_STOPPING_EVT:
                if (seqp->state == AL_PLAYING) {
                    n_alEvtqFlushType(&seqp->evtq, AL_SEQ_REF_EVT);
                    n_alEvtqFlushType(&seqp->evtq, AL_CSP_NOTEOFF_EVT);
                    n_alEvtqFlushType(&seqp->evtq, AL_SEQP_MIDI_EVT);
                    for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
                        if (n_voiceNeedsNoteKill(seqp, &vs->voice, 50000)) {
                            n_seqpReleaseVoice(seqp, &vs->voice, 50000);
                        }
                    }
                    seqp->state = AL_STOPPING;
                    evt.type = AL_SEQP_STOP_EVT;
                    alEvtqPostEvent(&seqp->evtq, (ALEvent *)&evt, AL_EVTQ_END);
                }
                break;

            case AL_SEQP_PRIORITY_EVT:
                chan = seqp->nextEvent.msg.sppriority.chan;
                seqp->chanState[chan].priority = seqp->nextEvent.msg.sppriority.priority;
                break;

            case AL_SEQP_SEQ_EVT:
                seqp->target = seqp->nextEvent.msg.spseq.seq;
                n_CSPSetUsptFromTempo(seqp, 500000.0f);
                if (seqp->bank) {
                    n_initFromBank(seqp, seqp->bank);
                }
                break;

            case AL_SEQP_BANK_EVT:
                seqp->bank = seqp->nextEvent.msg.spbank.bank;
                n_initFromBank(seqp, seqp->bank);
                break;

            case AL_SEQ_END_EVT:
            case AL_TEMPO_EVT:
            case AL_SEQ_MIDI_EVT:
                break;
        }
        seqp->nextDelta = n_alEvtqNextEvent(&seqp->evtq, &seqp->nextEvent);
    } while (seqp->nextDelta == 0);

    seqp->curTime += seqp->nextDelta;
    return seqp->nextDelta;
}

#include "PR/n_libaudio.h"


// Read and act on the next event of the sequence.
void n_CSPHandleNextSeqEvent(N_ALCSPlayer *seqp) {
    N_ALEvent evt;

    if (seqp->target == NULL) {
        return;
    }
    n_alCSeqNextEvent(seqp->target, (ALEvent *)&evt);
    switch (evt.type) {
        case AL_SEQ_MIDI_EVT:
            n_CSPHandleMIDIMsg(seqp, &evt);
            n_CSPPostNextSeqEvent(seqp);
            break;
        case AL_TEMPO_EVT:
            n_CSPHandleMetaMsg(seqp, &evt);
            n_CSPPostNextSeqEvent(seqp);
            break;
        case AL_SEQ_END_EVT:
            seqp->state = AL_STOPPING;
            evt.type = AL_SEQP_STOP_EVT;
            alEvtqPostEvent(&seqp->evtq, (ALEvent *)&evt, AL_EVTQ_END);
            break;
        case AL_TRACK_END:
        case AL_CSP_LOOPSTART:
        case AL_CSP_LOOPEND:
            n_CSPPostNextSeqEvent(seqp);
            break;
    }
}

ALSound *n_lookupSoundQuick(N_ALCSPlayer *seqp, u8 key, u8 vel, u8 chan);
N_ALVoiceState *n_mapVoice(N_ALCSPlayer *seqp, u8 key, u8 vel, u8 chan);
N_ALVoiceState *n_lookupVoice(N_ALCSPlayer *seqp, u8 key, u8 chan);
u8 n_vsPan(N_ALVoiceState *vs, N_ALCSPlayer *seqp);
void n_alSynStartVoiceParams(N_ALVoice *voice, ALWaveTable *w, f32 pitch, s16 vol, u8 pan, u8 fxmix, ALMicroTime t);
void n_setInstChanState(N_ALCSPlayer *seqp, ALInstrument *inst, u8 chan);
void n_alSynSetFXMix(N_ALVoice *voice, u8 fxmix);
void n_alSynSetPan(N_ALVoice *voice, u8 pan);

// Act on one MIDI message (notes, controllers, program and pitch bend changes).
void n_CSPHandleMIDIMsg(N_ALCSPlayer *seqp, N_ALEvent *event) {
    N_ALVoice *voice;
    N_ALVoiceState *vs;
    s32 status;
    u8 chan;
    u8 key;
    u8 vel;
    u8 byte1;
    u8 byte2;
    ALMIDIEvent *midi = &event->msg.midi;
    s16 vol;
    ALSound *sound;
    s16 cents;
    f32 pitch, oscValue;
    u8 fxmix;
    void *oscState;
    ALInstrument *inst;
    u8 pan;
    ALMicroTime deltaTime;
    N_ALEvent evt;
    ALVoiceConfig config;

    status = midi->status & AL_MIDI_StatusMask;
    chan = midi->status & AL_MIDI_ChannelMask;
    byte1 = key = midi->byte1;
    byte2 = vel = midi->byte2;

    switch (status) {
        case AL_MIDI_NoteOn:
            if (vel != 0) {
                if (seqp->state != AL_PLAYING) {
                    break;
                }
                sound = n_lookupSoundQuick(seqp, key, vel, chan);
                if (sound == NULL) {
                    break;
                }
                config.priority = seqp->chanState[chan].priority;
                config.fxBus = 0;
                config.unityPitch = 0;
                vs = n_mapVoice(seqp, key, vel, chan);
                if (vs == NULL) {
                    break;
                }
                voice = &vs->voice;
                n_alSynAllocVoice(voice, &config);
                vs->sound = sound;
                vs->envPhase = AL_PHASE_ATTACK;
                if (seqp->chanState[chan].sustain > AL_SUSTAIN) {
                    vs->phase = AL_PHASE_SUSTAIN;
                } else {
                    vs->phase = AL_PHASE_NOTEON;
                }
                cents = (key - sound->keyMap->keyBase) * 100 + sound->keyMap->detune;
                vs->pitch = alCents2Ratio(cents);
                vs->envGain = sound->envelope->attackVolume;
                vs->envEndTime = seqp->curTime + sound->envelope->attackTime;

                vs->flags = 0;
                inst = seqp->chanState[chan].instrument;

                oscValue = (f32)AL_VOL_FULL;
                if (inst->tremType) {
                    if (seqp->initOsc) {
                        deltaTime = (*seqp->initOsc)(&oscState, &oscValue, inst->tremType, inst->tremRate, inst->tremDepth, inst->tremDelay);
                        if (deltaTime) {
                            evt.type = AL_TREM_OSC_EVT;
                            evt.msg.osc.vs = vs;
                            evt.msg.osc.oscState = oscState;
                            alEvtqPostEvent(&seqp->evtq, (ALEvent *)&evt, deltaTime);
                            vs->flags |= 1;
                        }
                    }
                }
                vs->tremelo = (u8)oscValue;

                oscValue = 1.0f;
                if (inst->vibType) {
                    if (seqp->initOsc) {
                        deltaTime = (*seqp->initOsc)(&oscState, &oscValue, inst->vibType, inst->vibRate, inst->vibDepth, inst->vibDelay);
                        if (deltaTime) {
                            evt.type = AL_VIB_OSC_EVT;
                            evt.msg.osc.vs = vs;
                            evt.msg.osc.oscState = oscState;
                            evt.msg.osc.chan = chan;
                            alEvtqPostEvent(&seqp->evtq, (ALEvent *)&evt, deltaTime);
                            vs->flags |= 2;
                        }
                    }
                }
                vs->vibrato = oscValue;

                pitch = vs->pitch * seqp->chanState[chan].pitchBend * vs->vibrato;
                fxmix = seqp->chanState[chan].fxmix;
                pan = n_vsPan(vs, seqp);
                vol = n_vsVol(vs, seqp);
                deltaTime = sound->envelope->attackTime;

                n_alSynStartVoiceParams(voice, sound->wavetable, pitch, vol, pan, fxmix, deltaTime);

                evt.type = AL_SEQP_ENV_EVT;
                evt.msg.vol.voice = voice;
                evt.msg.vol.vol = sound->envelope->decayVolume;
                evt.msg.vol.delta = sound->envelope->decayTime;

                alEvtqPostEvent(&seqp->evtq, (ALEvent *)&evt, deltaTime);

                if (midi->duration) {
                    evt.type = AL_CSP_NOTEOFF_EVT;
                    evt.msg.midi.status = chan | AL_MIDI_NoteOff;
                    evt.msg.midi.byte1 = key;
                    evt.msg.midi.byte2 = 0;
                    deltaTime = seqp->uspt * midi->duration;
                    alEvtqPostEvent(&seqp->evtq, (ALEvent *)&evt, deltaTime);
                }
                break;
            }

        case AL_MIDI_NoteOff:
            vs = n_lookupVoice(seqp, key, chan);
            if (vs == NULL) {
                break;
            }
            if (vs->phase == AL_PHASE_SUSTAIN) {
                vs->phase = AL_PHASE_SUSTREL;
            } else {
                vs->phase = AL_PHASE_RELEASE;
                n_seqpReleaseVoice(seqp, &vs->voice, vs->sound->envelope->releaseTime);
            }
            break;

        case AL_MIDI_PolyKeyPressure:
            vs = n_lookupVoice(seqp, key, chan);
            if (vs == NULL) {
                break;
            }
            vs->velocity = vel;
            n_alSynSetVol(&vs->voice, n_vsVol(vs, seqp), n_vsDelta(vs, seqp->curTime));
            break;

        case AL_MIDI_ChannelPressure:
            for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
                if (vs->channel == chan) {
                    vs->velocity = byte1;
                    n_alSynSetVol(&vs->voice, n_vsVol(vs, seqp), n_vsDelta(vs, seqp->curTime));
                }
            }
            break;

        case AL_MIDI_ControlChange:
            switch (byte1) {
                case AL_MIDI_PAN_CTRL:
                    seqp->chanState[chan].pan = byte2;
                    for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
                        if (vs->channel == chan) {
                            pan = n_vsPan(vs, seqp);
                            n_alSynSetPan(&vs->voice, pan);
                        }
                    }
                    break;
                case AL_MIDI_VOLUME_CTRL:
                    seqp->chanState[chan].vol = byte2;
                    for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
                        if ((vs->channel == chan) && (vs->envPhase != AL_PHASE_RELEASE)) {
                            vol = n_vsVol(vs, seqp);
                            n_alSynSetVol(&vs->voice, vol, n_vsDelta(vs, seqp->curTime));
                        }
                    }
                    break;
                case AL_MIDI_PRIORITY_CTRL:
                    seqp->chanState[chan].priority = byte2;
                    break;
                case AL_MIDI_SUSTAIN_CTRL:
                    seqp->chanState[chan].sustain = byte2;
                    for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
                        if ((vs->channel == chan) && (vs->phase != AL_PHASE_RELEASE)) {
                            if (byte2 > AL_SUSTAIN) {
                                if (vs->phase == AL_PHASE_NOTEON) {
                                    vs->phase = AL_PHASE_SUSTAIN;
                                }
                            } else {
                                if (vs->phase == AL_PHASE_SUSTAIN) {
                                    vs->phase = AL_PHASE_NOTEON;
                                } else if (vs->phase == AL_PHASE_SUSTREL) {
                                    vs->phase = AL_PHASE_RELEASE;
                                    n_seqpReleaseVoice(seqp, &vs->voice, vs->sound->envelope->releaseTime);
                                }
                            }
                        }
                    }
                    break;
                case AL_MIDI_FX1_CTRL:
                    seqp->chanState[chan].fxmix = byte2;
                    for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
                        if (vs->channel == chan) {
                            n_alSynSetFXMix(&vs->voice, byte2);
                        }
                    }
                    break;
                default:
                    break;
            }
            break;

        case AL_MIDI_ProgramChange:
            if (key < seqp->bank->instCount) {
                inst = seqp->bank->instArray[key];
                n_setInstChanState(seqp, inst, chan);
            }
            break;

        case AL_MIDI_PitchBendChange: {
            s32 bendVal;
            f32 bendRatio;
            s32 cents2;

            bendVal = ((byte2 << 7) + byte1) - 8192;
            cents2 = (seqp->chanState[chan].bendRange * bendVal) / 8192;
            bendRatio = alCents2Ratio(cents2);
            seqp->chanState[chan].pitchBend = bendRatio;
            for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
                if (vs->channel == chan) {
                    n_alSynSetPitch(&vs->voice, vs->pitch * bendRatio * vs->vibrato);
                }
            }
        } break;

        default:
            break;
    }
}

void n_CSPRepostEvent(ALEventQueue *evtq, ALEventListItem *item);

// Act on a tempo change, rescaling the note-off times that are already queued.
void n_CSPHandleMetaMsg(N_ALCSPlayer *seqp, N_ALEvent *event) {
    ALTempoEvent *tevt = &event->msg.tempo;
    N_ALEvent evt;
    s32 tempo;
    s32 oldUspt;
    u32 ticks;
    ALMicroTime tempDelta, curDelta = 0;
    ALEventListItem *thisNode, *nextNode, *firstTemp = 0;

    if (event->msg.tempo.status == AL_MIDI_Meta) {
        if (event->msg.tempo.type == AL_MIDI_META_TEMPO) {
            oldUspt = seqp->uspt;
            tempo = (tevt->byte1 << 16) | (tevt->byte2 << 8) | (tevt->byte3 << 0);
            n_CSPSetUsptFromTempo(seqp, (f32)tempo);

            thisNode = (ALEventListItem *)seqp->evtq.allocList.next;
            while (thisNode) {
                curDelta += thisNode->delta;
                nextNode = (ALEventListItem *)thisNode->node.next;
                if (thisNode->evt.type == AL_CSP_NOTEOFF_EVT) {
                    alUnlink((ALLink *)thisNode);

                    if (firstTemp) {
                        alLink((ALLink *)thisNode, (ALLink *)firstTemp);
                    } else {
                        thisNode->node.next = 0;
                        thisNode->node.prev = 0;
                        firstTemp = thisNode;
                    }
                    tempDelta = curDelta;
                    if (nextNode) {
                        curDelta -= thisNode->delta;
                        nextNode->delta += thisNode->delta;
                    }
                    thisNode->delta = tempDelta;
                }
                thisNode = nextNode;
            }

            thisNode = firstTemp;
            while (thisNode) {
                nextNode = (ALEventListItem *)thisNode->node.next;
                ticks = thisNode->delta / oldUspt;
                thisNode->delta = ticks * seqp->uspt;
                n_CSPRepostEvent(&seqp->evtq, thisNode);
                thisNode = nextNode;
            }
        }
    }
}

// Insert an event item into the queue at its delta time.
void n_CSPRepostEvent(ALEventQueue *evtq, ALEventListItem *item) {
    OSIntMask mask;
    ALLink *node;
    ALEventListItem *nextItem;

    mask = osSetIntMask(OS_IM_NONE);
    for (node = &evtq->allocList; node != 0; node = node->next) {
        if (!node->next) {
            alLink((ALLink *)item, node);
            break;
        } else {
            nextItem = (ALEventListItem *)node->next;
            if (item->delta < nextItem->delta) {
                nextItem->delta -= item->delta;
                alLink((ALLink *)item, node);
                break;
            }
            item->delta -= nextItem->delta;
        }
    }
    osSetIntMask(mask);
}

#include "PR/n_libaudio.h"

// The compressed MIDI sequence player (libaudio's CSP player, N_AUDIO version).

// Microseconds per tick from a tempo.
void n_CSPSetUsptFromTempo(N_ALCSPlayer *seqp, f32 tempo) {
    if (seqp->target) {
        seqp->uspt = (s32)((f32)tempo * seqp->target->qnpt);
    } else {
        seqp->uspt = 488;
    }
}

char __alCSeqNextDelta(void *seq, s32 *deltaTicks);

// Queue the event that reads the next sequence entry.
void n_CSPPostNextSeqEvent(N_ALCSPlayer *seqp) {
    N_ALEvent evt;
    s32 deltaTicks;

    if (seqp->state != AL_PLAYING || seqp->target == NULL) {
        return;
    }
    if (!__alCSeqNextDelta(seqp->target, &deltaTicks)) {
        return;
    }
    evt.type = AL_SEQ_REF_EVT;
    alEvtqPostEvent((ALEventQueue *)&seqp->evtq, (ALEvent *)&evt, deltaTicks * seqp->uspt);
}
