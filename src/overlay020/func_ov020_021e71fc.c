typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c0274(int player, int slot);
extern int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021c6c50(int player, int slot);
extern int func_ov020_021c6fc0(int player, int slot);
extern u16 func_ov020_021bc6d8(int player, int slot, int requireActive);

int func_ov020_021e71fc(Ov020Effect *effect, int player, int slot) {
    int type;

    if (slot >= 5) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->id == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    type = func_ov020_021c6c50(player, slot);
    switch (effect->id) {
    case 0x119a:
        return type == 1;
    case 0x14d3:
        return type == 15 || type == 18;
    case 0x14e0:
        return func_ov020_021c6fc0(player, slot) <= 800;
    case 0x15e4:
        if (((func_ov020_021ca8b8(player, slot)->unk14 >> 21) & 1) +
                ((func_ov020_021ca8b8(player, slot)->unk14 >> 22) & 1)) {
            if (func_ov020_021bc6d8(player, slot, 0) != 0xffff) {
                return 1;
            }
        }
        return 0;
    case 0x16ce:
        return type == 11 || type == 12;
    }
    return 0;
}
