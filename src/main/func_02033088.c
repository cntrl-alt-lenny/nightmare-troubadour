typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    void *head;
    void *tail;
    u16 count;
    u16 linkOffset;
} FndList;

typedef struct {
    void *unk0;
    unsigned int unk4;
} FsFileId;

typedef struct {
    u8 pad0[0x20];
    u32 unk20;
    u8 pad24[0x20];
} FsFile;

typedef struct SoundRamp {
    int current;
    int target;
    short step;
    short frames;
} SoundRamp;

typedef struct SndStrm {
    u8 pad0[0x5c];
} SndStrm;

typedef struct StreamNode {
    u8 pad0[0x18];
} StreamNode;

typedef struct StreamPlayer {
    u8 pad0[4];
    SndStrm strm;
    u32 unk60;
    u32 unk64;
    u8 pad68[0xc];
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    SoundRamp unk88;
    SoundRamp unk94;
    SoundRamp unkA0;
    u8 padAC[4];
    u16 unkB0;
    u8 padB2[0xa];
    u8 unkBC;
    u8 padBD[7];
} StreamPlayer;

typedef struct OSThread OSThread;

extern FndList data_021acfa8;
extern FndList data_021acfb4;
extern StreamNode data_021ad064[];
extern StreamPlayer data_021ad2a4[];
extern char *data_021acfa4;
extern OSThread data_021acfd0;

extern void NNS_FndInitList(FndList *p, unsigned short v);
extern void NNS_FndAppendListObject(void *list, void *object);
extern void NNS_SndArcGetFileID(FsFileId *out);
extern void FS_InitFile(void *file);
extern int FS_OpenFileFast(void *file, FsFileId id);
extern void NNS_SndStrmInit(SndStrm *strm);
extern void func_0202cae4(SoundRamp *ramp, int value);
extern int FS_CloseFile(void *arg);
extern void func_02031a38(void *arg);
extern void func_020486d8(OSThread *thread, void (*func)(void *), void *arg, void *stack, u32 stackSize, u32 prio);
extern void OS_WakeupThreadDirect(void *thread);

void func_02033088(int priority) {
    StreamPlayer *player = data_021ad2a4;
    int i;
    StreamNode *node;
    FsFileId fileId;
    FsFile file;

    NNS_FndInitList(&data_021acfa8, 0);
    NNS_FndInitList(&data_021acfb4, 0);
    node = data_021ad064;
    for (i = 0; i < 24; i++, node++) {
        NNS_FndAppendListObject(&data_021acfb4, node);
    }
    NNS_SndArcGetFileID(&fileId);
    FS_InitFile(&file);
    FS_OpenFileFast(&file, fileId);
    for (i = 0; i < 8; i++, player++) {
        player->unkBC = i;
        player->unk64 = file.unk20;
        player->unk60 = player->unk64;
        NNS_SndStrmInit(&player->strm);
        player->unkB0 = 0;
        player->unk74 = 0;
        player->unk78 = 0;
        player->unk7c = 0;
        player->unk80 = 0;
        player->unk84 = 0;
        func_0202cae4(&player->unk88, 127);
        func_0202cae4(&player->unk94, 127);
        func_0202cae4(&player->unkA0, 64);
    }
    FS_CloseFile(&file);
    func_020486d8(&data_021acfd0, func_02031a38, 0, data_021acfa4 + 0x400, 0x400, priority);
    OS_WakeupThreadDirect(&data_021acfd0);
}
