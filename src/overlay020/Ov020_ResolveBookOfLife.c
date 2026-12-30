typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u8 pad4[4];
    u16 targets[2];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

typedef struct {
    u8 pad0[0x414];
    UnkCard unk414[95];
    UnkCard unk590[143];
} UnkPlayer;

extern UnkState data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];

extern u32 Ov020_FindCard(u32 copy);
extern int func_ov020_021c5168(int player, int gravePlayer, int graveIndex);
extern void func_ov020_022410f8(int player, UnkCard *card, int faceUp, u32 sourceAndFlags);
extern int func_ov020_021c9d34(int player);
extern void func_ov020_021d4874(int player, UnkCard *card, int opposing);

int Ov020_ResolveBookOfLife(Ov020Effect *effect) {
    switch (data_ov020_02280274.resolveResult) {
    case 0x80: {
        u32 location = Ov020_FindCard(effect->targets[0]);
        int player = (u8)location;
        int area = (u8)((u16)location >> 8);
        int index = (u16)(location >> 16);

        if (area == 14 && func_ov020_021c5168(effect->player, player, index) != 0) {
            func_ov020_022410f8(effect->player, &data_ov020_0228104c[player & 1].unk414[index], 1, 0x20);
        }
        return 0x7f;
    }
    case 0x7f:
        if (func_ov020_021c9d34(effect->player) != 0) {
            u32 location = Ov020_FindCard(effect->targets[1]);
            int area = (u8)((u16)location >> 8);

            if (area == 14) {
                int player = (u8)location;
                int index = (u16)(location >> 16);

                func_ov020_021d4874(data_ov020_0228104c[player & 1].unk414[index].player,
                        &data_ov020_0228104c[player & 1].unk414[index],
                        effect->player != data_ov020_0228104c[player & 1].unk414[index].player);
            }
        }
        return 0x7e;
    }
    return 0;
}
