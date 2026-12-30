typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int adpcm;
    u32 offset;
    u16 filled;
} SoundStreamChannel;

typedef struct {
    u32 samplePosition;
    u16 blockCount;
    u16 filled;
    SoundStreamChannel channels[2];
} SoundStreamCursor;

typedef struct {
    char pad0[0x19];
    u8 loop;
    char pad1a[6];
    u32 loopStart;
    u32 sampleCount;
    u32 dataOffset;
} SoundStreamHeader;

typedef struct {
    char pad0[0x60];
    int romBase[2];
    u32 pos;
    u32 channelOffset;
    u32 end;
    SoundStreamHeader *header;
    SoundStreamCursor *cursors;
    char pad7c[0x34];
    u16 flags;
    u16 blockSamples;
    char padb4[4];
    u16 channelCount;
    char padba[4];
    u8 sampleBytes;
} SoundStreamPlayer;

extern void DC_InvalidateRange(void *p, unsigned int size);
extern int func_0202f708(int *pos, int offset, void *buf, int count);
extern void MI_CpuFill8(void *dst, u8 value, u32 size);

int Sound_ReadStreamPcm(SoundStreamPlayer *player, void **buffers, int index) {
    int i = 0;
    SoundStreamCursor *cursor = &player->cursors[index];
    int total = 0;
    int samples = player->blockSamples;
    int stride = player->sampleBytes;
    int *romBase = &player->romBase[index];
    int done;

    do {
        u32 offset = cursor->channels[i].offset;

        done = cursor->channels[i].filled;
        if (done < samples) {
            int last;
            int count;
            int bytes;
            char *dest;
            u32 source;

            DC_InvalidateRange(buffers[i], 0x200);
            last = 0;
            count = samples - done;
            if (offset + count >= player->end) {
                last = 1;
                count = player->end - offset;
            }
            dest = (char *)buffers[i] + done * stride;
            bytes = count * stride;
            source = player->header->dataOffset + player->pos + offset * stride;
            if (i != 0) {
                source += player->channelOffset;
            }
            if (index == 0) {
                int lines = 0xc0 - *(volatile u16 *)0x04000006;

                if (lines > 0 && lines <= 10) {
                    return 0;
                }
            }
            if (func_0202f708(romBase, source, dest, bytes) == 0) {
                return 0;
            }
            done += count;
            cursor->channels[i].offset += count;
            cursor->channels[i].filled = done;
            if (last) {
                cursor->channels[i].offset = player->header->loopStart;
                if (player->header->loop == 0) {
                    int remain = samples - count;

                    if (remain > 0) {
                        MI_CpuFill8(dest + bytes, 0, remain * stride);
                    }
                    cursor->channels[i].filled = samples;
                    done = samples;
                    cursor->channels[i].offset = player->header->sampleCount;
                    player->flags |= 2;
                }
            }
        }
        total += done;
        i++;
    } while (i < player->channelCount);
    if (total != samples * player->channelCount) {
        return 0;
    }
    cursor->samplePosition = cursor->channels[0].offset;
    cursor->blockCount++;
    return 1;
}
