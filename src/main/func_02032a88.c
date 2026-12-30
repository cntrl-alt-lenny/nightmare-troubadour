#include <nitro/io.h>
#include "game/sound.h"
#include "game/types.h"

extern void DC_InvalidateRange(void *p, unsigned int size);
extern int func_0202f708(int *pos, int offset, void *buf, int count);

int func_02032a88(SoundStreamPlayer *player, int index) {
    u32 i;
    u32 block;
    u32 samples;
    u32 length;
    int last;
    u32 source;
    int *romBase;
    u32 blockOffset;
    SoundStreamCursor *cursor;
    SoundStreamCursor *cursors;
    void *buffers[2];

    cursors = player->cursors;
    buffers[0] = (u8 *)player->adpcm + (index << 9);
    buffers[1] = (u8 *)player->adpcm + 0x400 + (index << 9);
    block = cursors[index].pos / 1016;
    blockOffset = block * 1016;
    cursor = &cursors[index];
    romBase = &player->romBase[index];
    i = 0;
    do {
        if (block != cursor->channels[i].unk0a) {
            samples = player->header->blockSamples;
            length = player->header->unk30;
            last = 0;
            if (block + 1 >= player->header->blockCount) {
                samples = player->header->lastBlockSamples;
                length = player->header->unk38;
                last = 1;
            }
            DC_InvalidateRange(buffers[i], 0x200);
            source = player->header->dataOffset + player->pos + player->channelCount * (block << 9);
            source += i * length;
            if (index == 0) {
                int lines = 0xc0 - REG_VCOUNT;

                if (lines > 0 && lines <= 10) {
                    return 0;
                }
            }
            if (func_0202f708(romBase, source, buffers[i], length) == 0) {
                return 0;
            }
            cursor->channels[i].offset = blockOffset + samples;
            cursor->channels[i].unk0a = block;
            if (last) {
                cursor->channels[i].offset = player->header->loopStart;
                if (player->header->loop == 0) {
                    cursor->channels[i].offset = player->header->sampleCount;
                    player->flags |= 2;
                }
            }
        }
        i++;
    } while (i < player->channelCount);
    return 1;
}
