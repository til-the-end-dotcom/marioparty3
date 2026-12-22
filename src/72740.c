#include "common.h"

// libultra audio: sets a voice's priority.
void func_80071B40_main(ALVoice *voice, s16 priority) {
    voice->priority = priority;
}
