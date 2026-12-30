#include "../game/sound_shared_work.h"

extern void DC_InvalidateRange(void *p, unsigned int size);

int func_0204b6b8(void) {
    DC_InvalidateRange(gSndSharedWork, sizeof(SoundSharedWork));
    return gSndSharedWork->playerStatus;
}
