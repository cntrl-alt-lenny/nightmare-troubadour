typedef struct {
    char pad0[0x1c];
    unsigned short unk1c;
} StreamHeader;

typedef struct {
    char pad0[0x20];
    unsigned int unk20;
} StreamData;

typedef struct {
    char pad0[0x74];
    StreamHeader *unk74;
    StreamData *unk78;
    char pad7c[0x34];
    unsigned short unkb0;
} StreamPlayer;

int func_0203170c(StreamPlayer *player) {
    int position;

    if ((player->unkb0 & 0x4000) == 0) {
        return 1;
    }
    position = player->unk78->unk20 * 1000 / player->unk74->unk1c;
    if (position == 0) {
        position = 1;
    }
    return position;
}
