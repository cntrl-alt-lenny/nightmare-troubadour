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

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021c6c50(int player, int slot);
extern int func_ov020_021c6c60(int player, int slot);
extern u32 Card_GetKind(int id);

int Ov020_FitsSlotOwnFaceUpGroupEffect(Ov020Effect *effect, int player, int slot) {
    if (player != effect->player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    switch (effect->id) {
    case 0x153d:
    case 0x15ae:
        return 1;
    case 0x1409:
        return func_ov020_021c6c50(player, slot) == 7 ? 1 : 0;
    case 0x14df:
        if (func_ov020_021c6c50(player, slot) == 1 && func_ov020_021c6c60(player, slot) >= 5) {
            return 1;
        }
        return 0;
    case 0x16a3:
        switch (func_ov020_021ca8b8(player, slot)->unk0) {
        case 0x1532:
        case 0x161e:
        case 0x1656:
        case 0x1685:
        case 0x1686:
            return 1;
        }
        break;
    case 0x17ab:
        if (Card_GetKind(func_ov020_021ca8b8(player, slot)->unk0) == 0 &&
                func_ov020_021c6c60(player, slot) == 2) {
            return 1;
        }
        return 0;
    case 0x17ac:
        if (Card_GetKind(func_ov020_021ca8b8(player, slot)->unk0) == 0 &&
                func_ov020_021c6c60(player, slot) == 1) {
            return 1;
        }
        return 0;
    case 0x1882:
        return func_ov020_021c6c50(player, slot) == 0xb ? 1 : 0;
    }
    return 0;
}
