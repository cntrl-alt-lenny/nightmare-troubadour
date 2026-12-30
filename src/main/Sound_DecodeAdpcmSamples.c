#include "game/sound.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern int func_02032e6c(SoundStreamPlayer *player, AdpcmState *out, int key, int channel);
extern void func_01ff8104(AdpcmState *state, const int *in, int count);
extern void func_01ff8000(const void *in, short *out, int count, int start, AdpcmState *state);
extern void MI_CpuFill8(void *dst, int value, u32 size);

static inline void SaveAdpcmState(SoundStreamPlayer *player, SoundStreamChannel *channel, int key) {
    int next = player->nextAdpcmSlot;
    AdpcmSlot *slots = player->state->slots;
    AdpcmSlot *slot = &slots[next];

    slot->key = key;
    slot->packed = channel->packed;
    player->nextAdpcmSlot = (next + 1) & 7;
}

int Sound_DecodeAdpcmSamples(SoundStreamPlayer *player, void **buffers, int index) {
    SoundStreamCursor *cursor;
    int block;
    u32 len;
    int pos;
    int count;
    int i;
    u32 offset;

    pos = player->state->cursors[index].samplePosition;
    block = pos / 1016;
    cursor = &player->state->cursors[index];
    offset = pos - block * 1016;
    len = player->header->blockSamples;
    if ((u32)(block + 1) >= player->header->blockCount) {
        len = player->header->lastBlockSamples;
    }
    count = player->end - pos;
    if (count > 0x100) {
        count = 0x100;
    }
    /* The adjustment uses the excess above 0x100. */
    if (cursor->filled + count > 0x100) {
        count = 0x200 - (cursor->filled + count);
    }
    if (offset + count > 1016) {
        count = 1016 - offset;
    }
    i = 0;
    do {
        u8 *in = player->adpcm[i][index] + (offset >> 1);
        SoundStreamChannel *channel = &cursor->channels[i];

        if (offset == 0) {
            channel->adpcm = *(const AdpcmState *)in;
        } else if (index != 0 || channel->adpcm.channel == 0xff) {
            if (func_02032e6c(player, &channel->adpcm, pos, i) == 0) {
                func_01ff8104(&channel->adpcm, (const int *)player->adpcm[i][index], offset);
            }
        }
        channel->adpcm.channel = i;
        func_01ff8000(in + 4, (short *)buffers[i] + cursor->filled, count, offset, &channel->adpcm);
        SaveAdpcmState(player, channel, pos + count);
        i++;
    } while (i < player->channelCount);
    cursor->samplePosition += count;
    cursor->filled += count;
    if (offset + count >= len && (u32)block + 1 >= player->header->blockCount) {
        cursor->samplePosition = player->header->loopStart;
        if (player->header->loop == 0) {
            cursor->samplePosition = player->header->sampleCount;
            count = 0x100 - cursor->filled;
            if (count != 0) {
                int start = 0x100 - count;

                i = 0;
                do {
                    MI_CpuFill8((short *)buffers[i] + start, 0, count * 2);
                    i++;
                } while (i < player->channelCount);
            }
            goto finished;
        }
    }
    if (cursor->filled >= 0x100) {
    finished: /* A padded final block and a full block share this completion exit. */
        cursor->blockCount++;
        Sound_ResetStreamBlockFill(cursor);
        return 1;
    }
    return 0;
}
