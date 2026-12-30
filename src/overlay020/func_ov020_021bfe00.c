typedef unsigned int u32;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 active;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

extern int Card_IsMonster(int id);
extern u32 Card_GetIcon(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_021bfe00(int player, int slot, int cardId) {
    if (cardId == 0) {
        return 0;
    }
    if (slot >= 5 && slot < 10) {
        if (Card_IsMonster(cardId)) {
            return 1;
        }
    }
    if (Card_GetIcon(cardId) == 3) {
        if (slot <= 4) {
            return 0;
        }
        if (slot > 10) {
            return 1;
        }
        return func_ov020_021ca8b8(player, slot)->active != 0;
    }
    switch (cardId) {
    case 0x1231:
    case 0x1238:
    case 0x13ea:
    case 0x1514:
        if (slot >= 5 && slot < 10) {
            if (func_ov020_021ca8b8(player, slot)->active) {
                if (!((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1)) {
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}
