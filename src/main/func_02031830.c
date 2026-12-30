typedef unsigned short u16;

typedef struct {
    char pad0[0x70];
} SndStrm;

typedef struct StreamPlayer {
    struct StreamPlayer **unk0;
    SndStrm unk4;
    char pad74[0x3c];
    u16 unkb0;
} StreamPlayer;

typedef struct {
    char pad0[8];
    StreamPlayer *unk8;
} StreamNode;

extern char data_021ab77c[];
extern char data_021ab768[];
extern char data_021acfa8[];
extern char data_021acfb4[];
extern void func_0203175c(StreamPlayer *player, int target, int frames);
extern void OS_LockMutex(void *mutex);
extern void OS_UnlockMutex(void *mutex);
extern void NNS_SndStrmStop(SndStrm *strm);
extern void func_02032268(StreamPlayer *player);
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void *NNS_FndGetNextListObject(void *list, void *object);
extern void NNS_FndRemoveListObject(void *list, void *object);
extern void NNS_FndAppendListObject(void *list, void *object);
extern void func_02032130(StreamPlayer *player);

void func_02031830(StreamPlayer *player, int fadeFrames) {
    int irq;
    StreamNode *node;
    int irq2;

    if (player == 0) {
        return;
    }
    if (fadeFrames != 0) {
        player->unkb0 |= 0x1000;
        func_0203175c(player, 0, fadeFrames);
        return;
    }
    player->unkb0 |= 1;
    OS_LockMutex(data_021ab77c);
    OS_LockMutex(data_021ab768);
    if (!(player->unkb0 & 0x2000)) {
        NNS_SndStrmStop(&player->unk4);
        func_02032268(player);
    }
    irq = OS_DisableIrq();
    node = 0;
    for (;;) {
        node = NNS_FndGetNextListObject(data_021acfa8, node);
        if (node == 0) {
            break;
        }
        if (node->unk8 == player) {
            NNS_FndRemoveListObject(data_021acfa8, node);
            irq2 = OS_DisableIrq();
            NNS_FndAppendListObject(data_021acfb4, node);
            OS_RestoreIrq(irq2);
        }
    }
    OS_RestoreIrq(irq);
    func_02032130(player);
    player->unkb0 = 0;
    *player->unk0 = 0;
    OS_UnlockMutex(data_021ab768);
    OS_UnlockMutex(data_021ab77c);
}
