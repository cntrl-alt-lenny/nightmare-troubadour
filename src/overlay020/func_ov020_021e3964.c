typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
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
    int player;
    int other;
    u8 pad8[0x20 - 0x8];
    int unk20;
    u8 pad24[0xa0 - 0x24];
    Unk_021ca8b8 unkA0[2];
} Ov020Battle;

extern Ov020Battle gOv020_Battle;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c0274(int player, int slot);

int func_ov020_021e3964(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (effect->player != player) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unk0 != 0x13c7) {
        return 0;
    }
    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    if (gOv020_Battle.other == player && gOv020_Battle.unk20 == slot) {
        return 0;
    }
    return func_ov020_021ca8b8(player, slot)->unkC != 0;
}
