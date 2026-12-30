typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_021efb00(Ov020Effect *effect, Ov020Effect *other);

int func_ov020_021f0114(int player, int index, Ov020Effect *other) {
    Ov020Effect card = {0};

    card.id = data_ov020_0228104c[player & 1].hand[index].id;
    card.player = (u16)player;
    card.slot = 11;
    card.swapPlayer = 0;
    card.copy = (u16)(data_ov020_0228104c[player & 1].hand[index].player +
        data_ov020_0228104c[player & 1].hand[index].index * 2);
    return func_ov020_021efb00(&card, other);
}
