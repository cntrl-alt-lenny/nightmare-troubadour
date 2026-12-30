#include "game/sound.h"
#include "game/sound_capture.h"

typedef struct {
    char pad0[8];
    SoundStreamPlayer *unk8;
} StreamNode;

extern char data_021ab77c[];
extern char data_021ab768[];
extern FndList data_021acfa8;
extern FndList data_021acfb4;
extern void OS_LockMutex(void *mutex);
extern void OS_UnlockMutex(void *mutex);
extern void func_02032268(SoundStreamPlayer *player);
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void *NNS_FndGetNextListObject(void *list, void *object);
extern void NNS_FndRemoveListObject(void *list, void *object);
extern void NNS_FndAppendListObject(void *list, void *object);
extern void func_02032130(SoundStreamPlayer *player);

void func_02031830(SoundStreamPlayer *player, int fadeFrames) {
    int irq;
    StreamNode *node;
    int irq2;

    if (player == 0) {
        return;
    }
    if (fadeFrames != 0) {
        player->flags |= 0x1000;
        func_0203175c(player, 0, fadeFrames);
        return;
    }
    player->flags |= 1;
    OS_LockMutex(data_021ab77c);
    OS_LockMutex(data_021ab768);
    if (!(player->flags & 0x2000)) {
        NNS_SndStrmStop(&player->stream);
        func_02032268(player);
    }
    irq = OS_DisableIrq();
    node = 0;
    for (;;) {
        node = NNS_FndGetNextListObject(&data_021acfa8, node);
        if (node == 0) {
            break;
        }
        if (node->unk8 == player) {
            NNS_FndRemoveListObject(&data_021acfa8, node);
            irq2 = OS_DisableIrq();
            NNS_FndAppendListObject(&data_021acfb4, node);
            OS_RestoreIrq(irq2);
        }
    }
    OS_RestoreIrq(irq);
    func_02032130(player);
    player->flags = 0;
    *player->owner = 0;
    OS_UnlockMutex(data_021ab768);
    OS_UnlockMutex(data_021ab77c);
}
