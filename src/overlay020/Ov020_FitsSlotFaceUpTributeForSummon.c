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

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_IsZoneUsable(int player, int slot);
extern int Card_HasSameName(int first, int second);
extern int Card_IsNinja(int id);

int Ov020_FitsSlotFaceUpTributeForSummon(Ov020Effect *effect, int player, int slot) {
    if (Ov020_CanTribute(effect->player, player, slot) == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->unkC == 0) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        if (effect->player != player) {
            return 0;
        }
        if (Ov020_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }
    switch (effect->id) {
    case 0x12c5:
        return Card_HasSameName(Ov020_GetSlot(player, slot)->id, 0xfe0);
    case 0x167d:
        return Card_HasSameName(Ov020_GetSlot(player, slot)->id, 0xfc9);
    case 0x1768:
        return Card_IsNinja(Ov020_GetSlot(player, slot)->id);
    default:
        return 1;
    }
}
