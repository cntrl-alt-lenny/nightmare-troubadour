#include <nitro/os_sync.h>
#include "game/sound.h"
#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[8];
    SoundStreamPlayer *unk8;
    void *unkc[2];
    u32 unk14;
} SoundStreamNode;

extern char data_021ab77c[];
extern FndList data_021acfa8;
extern FndList data_021acfb4;

extern void OS_LockMutex(void *mutex);
extern void OS_UnlockMutex(void *mutex);
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void *NNS_FndGetNextListObject(void *list, void *object);
extern void NNS_FndRemoveListObject(void *list, void *object);
extern void NNS_FndAppendListObject(void *list, void *object);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

void func_02031a38(void *arg) {
    int slot;
    SoundStreamNode *node;
    SoundStreamPlayer *player;
    SoundStreamCursor *cursor;
    u32 size;
    int i;
    int irq;

    for (;;) {
        OS_SleepThread(0);
        for (;;) {
            OS_LockMutex(data_021ab77c);
            irq = OS_DisableIrq();
            node = NNS_FndGetNextListObject(&data_021acfa8, 0);
            if (node) {
                node->unk8->unkba--;
                NNS_FndRemoveListObject(&data_021acfa8, node);
            }
            OS_RestoreIrq(irq);
            if (!node) {
                OS_UnlockMutex(data_021ab77c);
                break;
            }
            player = node->unk8;
            if (player->flags & 0x8000) {
                cursor = player->cursors + 1;
                if (player->flags & 4) {
                    player->unkc0--;
                    if (player->unkc0 <= 0) {
                        player->flags |= 1;
                    }
                }
                if (!(player->flags & 0x4000) && cursor->blockCount >= 4U) {
                    player->flags |= 0x4000;
                }
                if (player->cursors->blockCount >= 16U && cursor->blockCount >= 16U) {
                    player->cursors->blockCount &= 0xf;
                    cursor->blockCount &= 0xf;
                }
                size = node->unk14;
                if (!(player->flags & 0x4000) || (player->flags & 5)) {
                    i = 0;
                    do {
                        MI_CpuClearFast(node->unkc[i], size);
                        i++;
                    } while (i < player->header->channelCount);
                    cursor->blockCount++;
                } else {
                    if (player->cursors->blockCount - cursor->blockCount <= 0) {
                        Sound_ResetStreamBlockFill(cursor);
                        cursor->channels[1].offset = cursor->pos;
                        cursor->channels[0].offset = cursor->channels[1].offset;
                        Sound_FillStreamBuffer(player, node->unkc, 1);
                    } else {
                        int offset;
                        int channel;
                        u32 pos;
                        u32 end;

                        channel = 0;
                        slot = (cursor->blockCount & 0xf) << 9;
                        offset = 0;
                        do {
                            MIi_CpuCopyFast(player->ringBuffer + offset + slot, node->unkc[channel], size);
                            offset += 0x2000;
                            channel++;
                        } while (channel < player->channelCount);
                        pos = cursor->pos + player->unkb6;
                        end = player->end;
                        if (pos >= end) {
                            pos = player->header->loopStart + (pos - end);
                            if (player->flags & 2) {
                                pos = end;
                            }
                        }
                        cursor->pos = pos;
                        cursor->blockCount++;
                    }
                    if (cursor->pos >= player->end) {
                        player->flags |= 4;
                        player->unkc0 = 2;
                    }
                }
            }
            irq = OS_DisableIrq();
            NNS_FndAppendListObject(&data_021acfb4, node);
            OS_RestoreIrq(irq);
            OS_UnlockMutex(data_021ab77c);
        }
    }
}
