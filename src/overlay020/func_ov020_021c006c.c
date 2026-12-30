typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    u32 unk8;
    u32 active;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

extern int Card_IsMonster(int id);
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern int func_ov020_021bce40(int player, int slot, int sourceId);
extern int Ov020_IsTrapMonster(int player, int slot);
extern int func_02029a50(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);

int func_ov020_021c006c(int player, int slot, int cardId, int sourceSlot, int check) {
    int notMonster = 1;

    if (sourceSlot < 5 || sourceSlot > 10) {
        if (Card_IsMonster(cardId)) {
            notMonster = 0;
        }
    }
    if (Ov020_GetSlot(player, slot)->active) {
        switch (Ov020_GetSlot(player, slot)->id) {
        case 0x150c:
            if (!((Ov020_GetSlot(player, slot)->unk14 >> 5) & 1) && slot >= 5 && cardId != 0
                && Ov020_GetEquippedSlot(player, slot) != 0xffff) {
                return 0;
            }
            break;
        case 0x1645:
            if (!((Ov020_GetSlot(player, slot)->unk14 >> 5) & 1) && slot <= 4 && cardId != 0
                && notMonster) {
                return 0;
            }
            break;
        }
        if (check && slot <= 4 && func_ov020_021bce40(player, slot, 0x150a)) {
            if (!Ov020_IsTrapMonster(player, slot) || !func_02029a50(cardId)) {
                return 0;
            }
        }
    } else if (slot >= 5 && cardId != 0) {
        if (Ov020_SlotHasEffect(0, 11, 0x153c)) {
            return 0;
        }
    }
    return 1;
}
