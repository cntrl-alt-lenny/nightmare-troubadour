#include "game/memory_clear.h"

typedef unsigned short u16;
typedef struct SoundStreamCursor {
    char pad0[4];
    u16 blockCount;
    char pad6[0x1a];
} SoundStreamCursor;

typedef struct SoundStreamPlayer {
    char pad0[0x78];
    SoundStreamCursor *cursors;
    void *waveBuffer;
    char *ringBuffer;
    char pad84[0x2c];
    u16 flags;
    char padB2[6];
    u16 channelCount;
    char padBA[4];
    unsigned char sampleBytes;
    char padBF[5];
} SoundStreamPlayer;

typedef SoundStreamPlayer StreamPlayer;
extern char data_021ab768[];
extern StreamPlayer data_021ad2a4[];
extern void OS_LockMutex(void *mutex);
extern void OS_UnlockMutex(void *mutex);
extern int Sound_FillStreamBuffer(SoundStreamPlayer *player, void **dest, int index);

static inline int GetReserveLevel(StreamPlayer *p) {
    int level;
    if (!(p->flags & 0x8000)) return 0;
    if (p->flags & 0x2000) return 32;
    if (p->flags & 2) return 32;
    level = p->cursors[0].blockCount - p->cursors[1].blockCount;
    if (level < 0) level = 0;
    if (p->sampleBytes == 1) level *= 2;
    if (p->channelCount == 1) level *= 2;
    return level;
}

static inline StreamPlayer *FindUrgentStream(void) {
    StreamPlayer *p;
    int i, min;
    StreamPlayer *candidate;
    candidate = data_021ad2a4;
    min = 16;
    p = 0;
    for (i = 0; i < 8; i++, candidate++) {
        if (candidate->flags & 0x8000) {
            int level = GetReserveLevel(candidate);
            if (level < min) {
                min = level;
                p = candidate;
            }
        }
    }
    return p;
}

void func_02032408(int arg) {
    StreamPlayer *p;
    int count = 1;

    if (!arg) count = 4;
    while (--count >= 0) {
        OS_LockMutex(data_021ab768);
        p = FindUrgentStream();
        if (p) {
            SoundStreamCursor *cursor = p->cursors;
            SoundStreamCursor *next = &cursor[1];
            if ((p->flags & 0x8000) && !(p->flags & 0x2010)) {
                int diff = cursor->blockCount - next->blockCount;
                if (diff < 15) {
                    if (diff < 0) {
                        p->flags |= 0x10;
                    } else {
                        int slot = (cursor->blockCount & 15) << 9;
                        if (p->flags & 3) {
                            int channel = 0;
                            do {
                                MI_CpuClearFast(p->ringBuffer + channel * 0x2000 + slot, 0x200);
                                channel++;
                            } while (channel < p->channelCount);
                            cursor->blockCount++;
                        } else {
                            void *rows[2];
                            rows[0] = p->ringBuffer + slot;
                            rows[1] = p->ringBuffer + 0x2000 + slot;
                            Sound_FillStreamBuffer(p, rows, 0);
                        }
                    }
                }
            }
        }
        OS_UnlockMutex(data_021ab768);
    }
}
