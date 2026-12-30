#include "game/sound.h"
#include "game/file_system.h"
#include <nnsys/fnd.h>
#include <nitro/fs.h>
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct StreamNode {
    u8 pad0[0x18];
} StreamNode;

typedef struct OSThread OSThread;

extern FndList data_021acfa8;
extern FndList data_021acfb4;
extern StreamNode data_021ad064[];
extern SoundStreamPlayer data_021ad2a4[];
extern char *data_021acfa4;
extern OSThread data_021acfd0;

extern void NNS_FndAppendListObject(void *list, void *object);
extern void NNS_SndArcGetFileID(FsFileId *out);
extern void NNS_SndStrmInit(SndStrm *stream);
extern void func_0202cae4(SoundRamp *ramp, int value);
extern int FS_CloseFile(void *arg);
extern void func_02031a38(void *arg);
extern void func_020486d8(OSThread *thread, void (*func)(void *), void *arg, void *stack, u32 stackSize, u32 prio);
extern void OS_WakeupThreadDirect(void *thread);

void func_02033088(int priority) {
    SoundStreamPlayer *player = data_021ad2a4;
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
        player->unkbc = i;
        player->romBase[1] = file.open.file.top;
        player->romBase[0] = player->romBase[1];
        NNS_SndStrmInit(&player->stream);
        player->flags = 0;
        player->header = 0;
        player->cursors = 0;
        player->unk7c = 0;
        player->ringBuffer = 0;
        player->adpcm = 0;
        func_0202cae4(&player->fade, 127);
        func_0202cae4(&player->volume, 127);
        func_0202cae4(&player->pan, 64);
    }
    FS_CloseFile(&file);
    func_020486d8(&data_021acfd0, func_02031a38, 0, data_021acfa4 + 0x400, 0x400, priority);
    OS_WakeupThreadDirect(&data_021acfd0);
}
