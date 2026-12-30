#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundStreamCursor {
    u32 unk0;
    u16 unk4;
    u16 unk6;
    u8 pad8[4];
    u32 unkc;
    u16 unk10;
    u8 pad12[6];
    u32 unk18;
    u16 unk1c;
    u8 pad1e[2];
} SoundStreamCursor;

typedef struct {
    u8 pad0[0x1a];
    u8 unk1a;
    u8 pad1b[5];
    u32 unk20;
} SoundStreamHeader;

typedef struct SoundStreamPlayer {
    u8 pad0[0x70];
    u32 unk70;
    SoundStreamHeader *unk74;
    SoundStreamCursor *unk78;
    u8 pad7c[4];
    u8 *unk80;
    u8 pad84[0x2c];
    u16 unkb0;
    u8 padb2[4];
    u16 unkb6;
    u16 unkb8;
    short unkba;
    u8 padbc[4];
    signed char unkc0;
} SoundStreamPlayer;

typedef struct {
    u8 pad0[8];
    SoundStreamPlayer *unk8;
    void *unkc[2];
    u32 unk14;
} SoundStreamNode;

extern char data_021ab77c[];
extern char data_021acfa8[];
extern char data_021acfb4[];

extern void OS_SleepThread(u16 *queue);
extern void OS_LockMutex(void *mutex);
extern void OS_UnlockMutex(void *mutex);
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void *NNS_FndGetNextListObject(void *list, void *object);
extern void NNS_FndRemoveListObject(void *list, void *object);
extern void NNS_FndAppendListObject(void *list, void *object);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern void Sound_ResetStreamBlockFill(SoundStreamCursor *cursor);
extern int Sound_FillStreamBuffer(SoundStreamPlayer *player, void **dest, int index);

void func_02031a38(void) {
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
            node = NNS_FndGetNextListObject(data_021acfa8, 0);
            if (node) {
                node->unk8->unkba--;
                NNS_FndRemoveListObject(data_021acfa8, node);
            }
            OS_RestoreIrq(irq);
            if (!node) {
                OS_UnlockMutex(data_021ab77c);
                break;
            }
            player = node->unk8;
            if (player->unkb0 & 0x8000) {
                cursor = player->unk78 + 1;
                if (player->unkb0 & 4) {
                    player->unkc0--;
                    if (player->unkc0 <= 0) {
                        player->unkb0 |= 1;
                    }
                }
                if (!(player->unkb0 & 0x4000) && cursor->unk4 >= 4U) {
                    player->unkb0 |= 0x4000;
                }
                if (player->unk78->unk4 >= 16U && cursor->unk4 >= 16U) {
                    player->unk78->unk4 &= 0xf;
                    cursor->unk4 &= 0xf;
                }
                size = node->unk14;
                if (!(player->unkb0 & 0x4000) || (player->unkb0 & 5)) {
                    i = 0;
                    do {
                        MI_CpuClearFast(node->unkc[i], size);
                        i++;
                    } while (i < player->unk74->unk1a);
                    cursor->unk4++;
                } else {
                    if (player->unk78->unk4 - cursor->unk4 <= 0) {
                        Sound_ResetStreamBlockFill(cursor);
                        cursor->unk18 = cursor->unk0;
                        cursor->unkc = cursor->unk18;
                        Sound_FillStreamBuffer(player, node->unkc, 1);
                    } else {
                        int offset;
                        int channel;
                        u32 pos;
                        u32 end;

                        channel = 0;
                        slot = (cursor->unk4 & 0xf) << 9;
                        offset = 0;
                        do {
                            MIi_CpuCopyFast(player->unk80 + offset + slot, node->unkc[channel], size);
                            offset += 0x2000;
                            channel++;
                        } while (channel < player->unkb8);
                        pos = cursor->unk0 + player->unkb6;
                        end = player->unk70;
                        if (pos >= end) {
                            pos = player->unk74->unk20 + (pos - end);
                            if (player->unkb0 & 2) {
                                pos = end;
                            }
                        }
                        cursor->unk0 = pos;
                        cursor->unk4++;
                    }
                    if (cursor->unk0 >= player->unk70) {
                        player->unkb0 |= 4;
                        player->unkc0 = 2;
                    }
                }
            }
            irq = OS_DisableIrq();
            NNS_FndAppendListObject(data_021acfb4, node);
            OS_RestoreIrq(irq);
            OS_UnlockMutex(data_021ab77c);
        }
    }
}
