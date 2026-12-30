#include "game/library_objects.h"
#include <nitro/mi.h>

typedef unsigned short u16;

typedef struct {
    char pad0[0x24];
    u16 unk24;
} Unk78;

typedef struct {
    char pad0[0x78];
    Unk78 *unk78;
    char pad7c[0x3c];
    u16 unkb8;
    short unkba;
} StreamPlayer;

typedef struct {
    char pad0[8];
    StreamPlayer *unk8;
    void *unkc[2];
    unsigned int unk14;
} StreamNode;

extern FndList data_021acfa8;
extern FndList data_021acfb4;
typedef struct OSThread OSThread;
extern OSThread data_021acfd0;
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void *NNS_FndGetNextListObject(void *list, void *object);
extern void NNS_FndRemoveListObject(void *list, void *object);
extern void NNS_FndAppendListObject(void *list, void *object);
extern void OS_WakeupThreadDirect(void *thread);

void func_020322ac(int status, int channelCount, void **buffers, unsigned int length, int format, void *arg) {
    StreamPlayer *player;
    StreamNode *node;
    int i;
    int irq;

    if (status == 0) {
        return;
    }
    player = arg;
    if (player->unkba >= 3) {
        node = 0;
        do {
            node = NNS_FndGetNextListObject(&data_021acfa8, node);
        } while (node != 0 && node->unk8 != player);
        i = 0;
        do {
            MI_CpuClearFast(node->unkc[i], length);
            i++;
        } while (i < player->unkb8);
        player->unk78->unk24++;
        NNS_FndRemoveListObject(&data_021acfa8, node);
        player->unkba--;
        irq = OS_DisableIrq();
        NNS_FndAppendListObject(&data_021acfb4, node);
        OS_RestoreIrq(irq);
    }
    irq = OS_DisableIrq();
    node = NNS_FndGetNextListObject(&data_021acfb4, 0);
    if (node != 0) {
        NNS_FndRemoveListObject(&data_021acfb4, node);
    }
    OS_RestoreIrq(irq);
    if (node == 0) {
        return;
    }
    node->unk8 = player;
    node->unkc[0] = buffers[0];
    node->unkc[1] = buffers[1];
    node->unk14 = length;
    player->unkba++;
    NNS_FndAppendListObject(&data_021acfa8, node);
    OS_WakeupThreadDirect(&data_021acfd0);
}
