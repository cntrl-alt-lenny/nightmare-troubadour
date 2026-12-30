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
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c3a58(int player, int slot);
extern int func_ov020_021c6c50(int player, int slot);
extern int func_ov020_021c6c60(int player, int slot);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Card_HasSameName(int first, int second);

int Ov020_FitsSlotTributeForSpecialSummon(Ov020Effect *effect, int player, int slot) {
    int level;
    int id;

    id = func_ov020_021ca8b8(player, slot)->id;
    if (id == 0) {
        return 0;
    }
    if (Ov020_CanTribute(effect->player, player, slot) == 0) {
        return 0;
    }
    if (effect->player != player) {
        if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
            return 0;
        }
    }
    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        if (effect->player != player) {
            return 0;
        }
        if (func_ov020_021c3a58(player, slot) == 0) {
            return 0;
        }
    }
    switch (effect->id) {
    case 0x13fc:
        return func_ov020_021c6c50(player, slot) == 10;
    case 0x140b:
    case 0x15a3:
        level = func_ov020_021c6c60(player, slot);
        if (level == 0) {
            return 0;
        }
        return Ov020_CountListableCards(effect->player, effect->id, level) != 0;
    case 0x1713:
        return Card_HasSameName(id, 0xfc9);
    case 0x1715:
        return func_ov020_021c6c50(player, slot) == 20;
    }
    return 1;
}
