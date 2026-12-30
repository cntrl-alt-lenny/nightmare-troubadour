#include "../game/sound_shared_work.h"

extern void DC_InvalidateRange(void *p, unsigned int size);

unsigned int SNDi_GetFinishedCommandTag(void) {
    DC_InvalidateRange(gSndSharedWork, sizeof(SoundSharedWork));
    return gSndSharedWork->finishedTag;
}
