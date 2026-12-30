typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u8 pad4[0x10];
    u16 stats[2];
} Ov020Effect;

typedef struct {
    int lifePoints;
    u8 pad4[0x7cc - 4];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];

int Ov020_AiRepliesWithSangaKazejinSuijin(Ov020Effect *effect) {
    u16 *stats = effect->stats;
    int opponent = 1 - effect->player;

    if (stats[1] >= data_ov020_0228104c[opponent & 1].lifePoints) {
        return 1;
    }
    return stats[0] >= stats[1];
}
