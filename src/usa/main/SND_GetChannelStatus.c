#include "../game/sound_shared_work.h"

extern void DC_InvalidateRange(void *p, unsigned int size);

int SND_GetChannelStatus(void) {
    DC_InvalidateRange(gSndSharedWork, sizeof(SoundSharedWork));
    return gSndSharedWork->channelStatus;
}
