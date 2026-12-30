typedef unsigned char u8;

typedef struct {
    u8 pad0[0x5c];
} SndStrm;

typedef struct {
    u8 pad0[0x48];
} File;

typedef struct {
    SndStrm strm;
    File file;
    u8 padA4[0x68];
    int active : 1;
    int playing : 1;
    int startRequested : 1;
} SndArcStrmPlayer;

typedef struct {
    u8 pad0[0x18];
} OSMutex;

typedef struct {
    u8 pad0[0x498];
    OSMutex mutex;
} StreamWork;

extern OSMutex data_021b277c;
extern StreamWork *data_021b22d4;

extern void OS_LockMutex(void *mutex);
extern void OS_UnlockMutex(void *mutex);
extern void NNS_SndStrmStop(SndStrm *strm);
extern void func_0204e3b0(File *file);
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
        func_0204e3b0(&player->file);
    }
    func_02041d68(player);
    OS_UnlockMutex(&data_021b277c);
    if (data_021b22d4 != 0) {
        OS_UnlockMutex(&data_021b22d4->mutex);
    }
}
