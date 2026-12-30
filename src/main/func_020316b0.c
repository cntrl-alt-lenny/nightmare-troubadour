typedef struct {
    char pad0[0xac];
    unsigned short unkac;
} StreamPlayer;

typedef struct {
    unsigned int unk0;
} StrmInfo;

typedef struct {
    char pad0[0x19];
    signed char unk19;
} ArchiveBlock;

extern void *NNS_SndArcGetStrmInfo(int idx);
extern ArchiveBlock *func_0202fa88(unsigned int fileId);

int func_020316b0(StreamPlayer *player) {
    StrmInfo *info;
    ArchiveBlock *block;

    info = NNS_SndArcGetStrmInfo(player->unkac);
    if (info == 0) {
        return 0;
    }
    block = func_0202fa88(info->unk0);
    if (block == 0) {
        return 0;
    }
    return block->unk19 == 1;
}
