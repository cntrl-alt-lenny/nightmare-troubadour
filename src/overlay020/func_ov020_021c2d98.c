typedef unsigned char u8;

typedef struct {
    u8 pad0[0x7cc];
} UnkPlayer;

typedef struct {
    UnkPlayer unk0[2];
    u8 padF98[8];
    int unkFA0;
} UnkDuel;

extern UnkDuel data_ov020_0228104c;

extern int func_ov020_021c4b44(int cardId);

int func_ov020_021c2d98(int cardId) {
    if (cardId == 0x10f4 && data_ov020_0228104c.unkFA0 == func_ov020_021c4b44(0x150b)) {
        return 1;
    }
    return data_ov020_0228104c.unkFA0 == func_ov020_021c4b44(cardId);
}
