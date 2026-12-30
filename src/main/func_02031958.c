typedef struct {
    char pad0[4];
    unsigned short unk4;
    char pad6[0x1e];
    unsigned short unk24;
} Cursors;

typedef struct {
    char pad0[0x78];
    Cursors *unk78;
    char pad7c[0x34];
    unsigned short unkb0;
    char padb2[6];
    unsigned short unkb8;
    char padba[4];
    unsigned char unkbe;
    char padbf[5];
} StreamPlayer;

extern StreamPlayer data_021ad2a4[];

static inline int GetReserveLevel(StreamPlayer *player) {
    int level;

    if (!(player->unkb0 & 0x8000)) {
        return 0;
    }
    if (player->unkb0 & 0x2000) {
        return 0x20;
    }
    if (player->unkb0 & 2) {
        return 0x20;
    }
    level = player->unk78->unk4 - player->unk78->unk24;
    if (level < 0) {
        level = 0;
    }
    if (player->unkbe == 1) {
        level <<= 1;
    }
    if (player->unkb8 == 1) {
        level <<= 1;
    }
    return level;
}

int func_02031958(void) {
    int i;
    int min;
    int count;
    StreamPlayer *player = data_021ad2a4;
    int level;

    count = 0;
    min = 0x10;
    for (i = 0; i < 8; i++, player++) {
        if (player->unkb0 & 0x8000) {
            level = GetReserveLevel(player);
            if (level < min) {
                min = level;
            }
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }
    if (min <= 0) {
        return 4;
    }
    if (min >= 0x10) {
        return 1;
    }
    if (min >= 8) {
        return 2;
    }
    return 3;
}
