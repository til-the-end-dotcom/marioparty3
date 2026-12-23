// Rumble Pak control. Requests are run on the controller (SI) thread; each retrace the motors are
// switched according to the mode: 1 stopping, 2 starting, 3 pulsing.

#include "common.h"
#include "siman.h"
#include "game/vibrator.h"

static OSPfs HuVibPfs[4];
static VibratorState HuVibratorTbl[4];
static functionListEntry sVibratorRetraceClient;
static functionListEntry sVibratorPreNmiClient;
static s16 vibratorActiveF;

// Per retrace update of the four motors.
void RetraceCallbackVibrator(void) {
    s16 i;
    VibratorState *state;
    OSPfs *pfs;

    if (vibratorActiveF == 0) {
        for (i = 0; i < 4; i++) {
            state = &HuVibratorTbl[i];
            pfs = &HuVibPfs[i];

            if (state->stat != 0) {
                if (state->duration != 0) {
                    state->duration--;
                    osMotorStop(pfs);
                }
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            state = &HuVibratorTbl[i];
            pfs = &HuVibPfs[i];

            switch (state->mode) {
                case 1:
                    // stopping mode
                    state->duration--;
                    if (state->duration == 0) {
                        state->stat = 1;
                        state->mode = 0;
                    }
                    osMotorStop(pfs);
                    break;

                case 2:
                    // starting mode
                    osMotorStart(pfs);
                    state->stat = 2;
                    state->mode = 0;
                    break;

                case 3:
                    // oscillating mode
                    if (state->timer <= 0) {
                        switch (state->stat) {
                            case 1:
                                if (state->onTime != 0) {
                                    osMotorStart(pfs);
                                    state->stat = 2;
                                    state->timer = state->onTime;
                                }
                                break;
                            case 2:
                                if (state->offTime != 0) {
                                    osMotorStop(pfs);
                                    state->stat = 1;
                                    state->timer = state->offTime;
                                }
                                break;
                        }
                    }
                    state->timer--;

                    // check if oscillation should end
                    if (state->duration != 0) {
                        state->duration--;
                        if (state->duration == 0) {
                            state->mode = 1;
                            state->duration = 3;
                        }
                    }
                    break;
            }
        }
    }
}

// Stop all motors when the reset button is pressed.
void PRENMICallbackVibrator(void) {
    s16 i;
    s16 id;

    vibratorActiveF = 0;

    for (i = 0; i < 4; ++i) {
        id = i;
        _ResetVibrator(&id);
    }
}

// Detect a Rumble Pak on each controller.
s32 _InitVibrator(void) {
    s16 i;

    for (i = 0; i < 4; ++i) {
        _ResetVibrator(&i);
    }

    return 0;
}

// Initialize the motors and register the retrace and reset callbacks.
void InitVibrator(void) {
    HuSiMessage siMesg;

    vibratorActiveF = 1;
    RequestSIFunction(&siMesg, &_InitVibrator, NULL, 1);
    AddSIClient(&sVibratorRetraceClient, 0, &RetraceCallbackVibrator);
    AddSIClient(&sVibratorPreNmiClient, 1, &PRENMICallbackVibrator);
}

// Set up one controller's motor and stop it; state 0 means no Rumble Pak.
s32 _ResetVibrator(s16 *contId) {
    s16 id;
    s32 result;

    id = *contId;
    result = osMotorInit(&siEventMesgQ, &HuVibPfs[id], (s32)id);
    if (result == 0) {
        HuVibratorTbl[*contId].stat = 1; // motor initialized and off
        osMotorStop(&HuVibPfs[*contId]);
    } else {
        HuVibratorTbl[*contId].stat = 0; // no rumble pak
    }
    HuVibratorTbl[*contId].mode = 0; // set to idle mode
    return result;
}

// Ask the SI thread to reset one controller's rumble.
void ResetVibrator(s16 contId) {
    HuSiMessage siMesg;
    RequestSIFunction(&siMesg, _ResetVibrator, &contId, 1);
}

// SI thread part of StartVibrator: set the controller's rumble mode to 2.
void _StartVibrator(s16 *contId) {
    VibratorState *state;

    state = &HuVibratorTbl[*contId];
    if (state->stat != 0) {
        state->mode = 2; // set to starting mode
    }
}

// Ask the SI thread to start rumble on a controller. Not called by any C code.
void StartVibrator(s16 contId) {
    HuSiMessage siMesg;
    RequestSIFunction(&siMesg, _StartVibrator, &contId, 1);
}

// SI thread part of StopVibrator: set the rumble mode to 1 for three frames.
void _StopVibrator(s16 *contId) {
    VibratorState *state;

    state = &HuVibratorTbl[*contId];
    if (state->stat != 0) {
        state->mode = 1;     // set to stopping mode
        state->duration = 3; // 3-frame wind-down
    }
}

// Ask the SI thread to stop rumble on a controller. Not called by any C code.
void StopVibrator(s16 contId) {
    HuSiMessage siMesg;
    RequestSIFunction(&siMesg, _StopVibrator, &contId, 1);
}

// Start pulsing: onTime frames on, offTime frames off, for duration frames (0 = until stopped).
void _RepeatVibrator(VibratorSetting *setting) {
    VibratorState *state;

    state = &HuVibratorTbl[setting->stateIdx];
    if (state->stat != 0) {
        state->stat = 1; // start with motor off
        state->mode = 3; // oscillating mode
        state->onTime = setting->onTime;
        state->offTime = setting->offTime;
        state->duration = setting->duration;
        state->timer = 0;
    }
}

// Rumble a controller in an on and off pattern for the given duration.
void RepeatVibrator(s16 contId, s16 onTime, s16 offTime, s16 duration) {
    HuSiMessage siMesg;
    VibratorSetting setting;

    setting.stateIdx = contId;
    setting.onTime = onTime;
    setting.offTime = offTime;
    setting.duration = duration;
    RequestSIFunction(&siMesg, _RepeatVibrator, &setting, 1);
}
