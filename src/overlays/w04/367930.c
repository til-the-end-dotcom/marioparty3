#include "common.h"

void w04_GameStart(void);
void w04_GameInit(void);
void w04_BoardStart(void);
void w04_BoardResume(void);
void w04_IntroStart(void);

OvlEntrypoint D_8011B710_w04[] = {
    { 0, w04_GameStart },
    { 1, w04_GameInit },
    { 2, w04_BoardStart },
    { 3, w04_BoardResume },
    { 4, w04_IntroStart },
    { -1, NULL },
};

// Entry point: run the handler for the event this overlay was called with.
void w04_OvlMain(void) {
    ovlEventCall(D_8011B710_w04, omovlevtno);
}
