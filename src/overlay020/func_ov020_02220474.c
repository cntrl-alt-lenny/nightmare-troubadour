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
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    u8 pad0[0xc];
    u32 handCount;
    u8 pad10[0x158 - 0x10];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 count;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021f01f4(int player, int side, int slot, Ov020Effect *other);
extern int func_ov020_02220730(int id);
extern int func_ov020_021f0114(int player, int index, Ov020Effect *other);

int func_ov020_02220474(Ov020Effect *effect, int player, int applyFilter) {
    int restricted = 0;
    int side, slot, id, handId;
    Ov020CardWord *card;
    u32 i;

    if (effect->unk2_12 == 0 || effect->unk2_12 == 3) {
        if (effect->player == player) {
            restricted = 1;
        }
    }
    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= 10; slot++) {
            id = func_ov020_021ca8b8(side, slot)->unk0;
            if (id != 0 && func_ov020_021f01f4(player, side, slot, effect) != 0) {
                if (!applyFilter || !restricted || func_ov020_02220730(id) != 0) {
                    return 1;
                }
            }
        }
    }
    i = 0;
    if (i < data_ov020_02281058[player & 1].count) {
        card = data_ov020_0228104c[player & 1].hand;
        do {
            handId = card->id;

            if (func_ov020_021f0114(player, i, effect) != 0) {
                if (!applyFilter || !restricted || func_ov020_02220730(handId) != 0) {
                    return 1;
                }
            }
            i++;
            card++;
        } while (i < data_ov020_0228104c[player & 1].handCount);
    }
    return 0;
}
