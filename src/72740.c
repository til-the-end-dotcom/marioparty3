#include "common.h"

// libultra audio: sets a voice's priority.
void n_alSynSetPriority(ALVoice *voice, s16 priority) {
    voice->priority = priority;
}
