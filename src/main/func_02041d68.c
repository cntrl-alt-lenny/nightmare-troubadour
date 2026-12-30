typedef unsigned char u8;

typedef struct {
    void *head;
    void *tail;
    unsigned short count;
    unsigned short offset;
} NNSFndList;

typedef struct SndArcStrmPlayer {
    u8 pad0[0x5c];
    u8 file[0xb0];
    int active : 1;
    int playing : 1;
    int startRequested : 1;
    u8 pad110[0xc];
    int channelRefs;
} SndArcStrmPlayer;

typedef struct {
    u8 pad0[0x4ac];
    NNSFndList unk4AC;
} StreamWork;

extern NNSFndList data_021b2790;
extern StreamWork *data_021b22d4;

extern void func_02041d20(SndArcStrmPlayer *player);
extern int FS_CloseFile(void *arg);
extern void func_02041cac(void *list, struct SndArcStrmPlayer *target);
extern void func_02041e78(SndArcStrmPlayer *self);

void func_02041d68(SndArcStrmPlayer *player) {
    if (player->active == 0) {
        return;
    }
    func_02041d20(player);
    FS_CloseFile(player->file);
    func_02041cac(&data_021b2790, player);
    if (data_021b22d4 != 0) {
        func_02041cac(&data_021b22d4->unk4AC, player);
    }
    func_02041e78(player);
}
