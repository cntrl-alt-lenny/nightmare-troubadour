typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c2d98(int cardId);
extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021be9b8(int player, int slot);

int func_ov020_021c0448(int player, int slot) {
    int id = func_ov020_021ca8b8(player, slot)->id;
    int result = 0;

    if (id == 0) {
        return result;
    }
    if (slot >= 5) {
        return result;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return result;
    }
    if (((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1) == 0) {
        switch (id) {
        case 0x12a8:
        case 0x13cd:
        case 0x1706:
        case 0x1709:
            if (func_ov020_021c2d98(0x10f4) != 0) {
                if (((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1) == 0) {
                    return 3;
                }
            }
            break;
        case 0x181a:
            result = 2;
            break;
        }
    }
    if (Ov020_CountActiveCards(0x1667) != 0) {
        if (func_ov020_021be9b8(player, slot) == 0) {
            return 3;
        }
    }
    return result;
}
