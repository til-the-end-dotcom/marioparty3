#include "common.h"
#include "PR/sndp.h"

void alSynRemovePlayer(ALPlayer *client) {
    ALPlayer *thing;
    ALPlayer *prev = NULL;
    OSIntMask mask;

    if (n_syn->head != NULL) {
        mask = osSetIntMask(OS_IM_NONE);
        for (thing = n_syn->head; thing != NULL; thing = thing->next) {
            if (thing == client) {
                if (prev) {
                    prev->next = thing->next;
                } else {
                    n_syn->head = thing->next;
                }
                client->next = NULL;
                break;
            }
            prev = thing;
        }
        osSetIntMask(mask);
    }

    mask = osSetIntMask(OS_IM_NONE);
    if ((ALPlayer *)n_syn->sndp == client) {
        n_syn->sndp = NULL;
    } else if (n_syn->unk_04 == client) {
        n_syn->unk_04 = NULL;
    } else if (n_syn->unk_08 == client) {
        n_syn->unk_08 = NULL;
    }
    osSetIntMask(mask);
}
