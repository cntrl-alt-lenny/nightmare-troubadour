#include "game/library_objects.h"
#include <nitro/os_thread.h>
typedef unsigned char u8;

extern OSMutex data_021b277c;

extern void OS_LockMutex(void *mutex);
extern void OS_UnlockMutex(void *mutex);
extern void NNS_SndStrmStop(SndStrm *strm);
struct FsFile;
extern void func_0204e3b0(struct FsFile *file);
extern void func_02041d68(SndArcStrmPlayer *player);

void func_02041dd8(SndArcStrmPlayer *player) {
    OS_LockMutex(&data_021b277c);
    if (data_021b22d4 != 0) {
        OS_LockMutex(&data_021b22d4->mutex);
    }
    if (player->playing) {
        NNS_SndStrmStop(&player->strm);
    }
    if (player->active) {
        func_0204e3b0((struct FsFile *)player->file);
    }
    func_02041d68(player);
    OS_UnlockMutex(&data_021b277c);
    if (data_021b22d4 != 0) {
        OS_UnlockMutex(&data_021b22d4->mutex);
    }
}
