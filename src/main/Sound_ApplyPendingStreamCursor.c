#include "game/sound.h"
#include <nitro/mi.h>

void Sound_ApplyPendingStreamCursor(SoundStreamPlayer *player, SoundStreamCursor *source) {
    SoundStreamCursor *dest;
    unsigned int i;

    if (!(player->flags & 0x10)) {
        return;
    }
    dest = player->cursors;
    if (source != dest + 1) {
        return;
    }
    if (player->decodeAdpcm) {
        i = 0;
        do {
            if (dest->channels[i].unk0a != source->channels[i].unk0a) {
                dest->channels[i].unk0a = source->channels[i].unk0a;
                MIi_CpuCopyFast(player->adpcm[i][1], player->adpcm[i][0], 0x200);
            }
            i++;
        } while (i < player->channelCount);
    }
    *dest = *source;
    Sound_ResetStreamBlockFill(dest);
    dest->channels[0].adpcm.channel = dest->channels[1].adpcm.channel = 0xff;
    player->flags &= ~0x10;
}
