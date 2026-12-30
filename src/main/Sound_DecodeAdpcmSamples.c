#include "game/sound.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    short sample;
    u8 index;
    u8 channel;
} AdpcmStateView;

typedef union {
    AdpcmStateView state;
    int packed;
} AdpcmStateWord;

typedef struct {
    AdpcmStateWord adpcm;
    int offset;
    u16 filled;
} SoundStreamChannelView;

typedef struct {
    int samplePosition;
    u16 blockCount;
    u16 filled;
    SoundStreamChannelView channels[2];
} SoundStreamCursorView;

typedef struct {
    int key;
    AdpcmStateWord adpcm;
} AdpcmSlot;

typedef struct {
    SoundStreamCursorView cursors[2];
    AdpcmSlot slots[8];
} SoundStreamData;

typedef struct {
    char pad0[0x19];
    u8 loop;
    char pad1a[6];
    int loopStart;
    int sampleCount;
    int dataOffset;
    u32 blockCount;
    char pad30[4];
    u32 blockSamples;
    char pad38[4];
    u32 lastBlockSamples;
} SoundStreamHeaderView;

typedef struct {
    char pad0[0x70];
    int end;
    SoundStreamHeaderView *header;
    SoundStreamData *data;
    char pad7c[8];
    u8 (*adpcm)[2][0x200];
    char pad88[0x2c];
    u16 nextAdpcmSlot;
    char padb6[2];
    u16 channelCount;
} SoundStreamPlayerView;

extern int func_02032e6c(SoundStreamPlayerView *player, AdpcmStateView *out, int key, int channel);
extern void func_01ff8104(AdpcmStateView *state, const void *in, int count);
extern void func_01ff8000(const void *in, short *out, int count, int start, AdpcmStateView *state);
extern void MI_CpuFill8(void *dst, int value, u32 size);

static inline void SaveAdpcmState(SoundStreamPlayerView *player, SoundStreamChannelView *channel, int key) {
    int next = player->nextAdpcmSlot;
    AdpcmSlot *slots = player->data->slots;
    AdpcmSlot *slot = &slots[next];

    slot->key = key;
    slot->adpcm.packed = channel->adpcm.packed;
    player->nextAdpcmSlot = (next + 1) & 7;
}

int Sound_DecodeAdpcmSamples(SoundStreamPlayerView *player, void **buffers, int index) {
    SoundStreamCursorView *cursor;
    int block;
    u32 len;
    int pos;
    int count;
    int i;
    u32 offset;

    pos = player->data->cursors[index].samplePosition;
    block = pos / 1016;
    cursor = &player->data->cursors[index];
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
        SoundStreamChannelView *channel = &cursor->channels[i];

        if (offset == 0) {
            channel->adpcm.state = *(const AdpcmStateView *)in;
        } else if (index != 0 || channel->adpcm.state.channel == 0xff) {
            if (func_02032e6c(player, &channel->adpcm.state, pos, i) == 0) {
                func_01ff8104(&channel->adpcm.state, player->adpcm[i][index], offset);
            }
        }
        channel->adpcm.state.channel = i;
        func_01ff8000(in + 4, (short *)buffers[i] + cursor->filled, count, offset, &channel->adpcm.state);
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
        Sound_ResetStreamBlockFill((SoundStreamCursor *)cursor);
        return 1;
    }
    return 0;
}
