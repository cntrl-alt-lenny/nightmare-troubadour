typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x3d8];
    Ov020CardWord unk3D8[(0x7cc - 0x3d8) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0xa0c];
    int unkA0C;
    u8 padA10[0x1c];
    int unkA2C;
} Unk_0228204c;

extern UnkPlayer data_ov020_0228104c[];
extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_021bf980(int player, int cardId);
extern void func_ov020_02240124(int a, int b, int c);

int func_ov020_0222be28(int player, int cardId) {
    UnkPlayer *state = &data_ov020_0228104c[player & 1];

    data_ov020_0228204c.unkA2C = player;
    data_ov020_0228204c.unkA0C = state->unk3D8[func_ov020_021bf980(player, cardId)].player
            + (state->unk3D8[func_ov020_021bf980(player, cardId)].index << 1);
    func_ov020_02240124(1, 1, 0);
    return 0;
}
