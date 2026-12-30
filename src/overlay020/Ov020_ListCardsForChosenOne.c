typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0x1a5c];
    u16 unk1a5c[4];
} UnkDuel;

extern UnkDuel data_ov020_0228104c;

extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForChosenOne(int player) {
    int i;
    int opponent = 1 - player;

    for (i = 0; i < 3; i++) {
        func_ov020_022222b8(opponent, 11, data_ov020_0228104c.unk1a5c[i + 1]);
    }
}
