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
extern int Card_IsFusion(int id);
extern int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);

int Ov020_FitsSlotMispolymerization(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->id == 0) {
        return 0;
    }
    if (Card_IsFusion(Ov020_GetSlot(player, slot)->id) == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->unkC == 0) {
        return 0;
    }
    return Ov020_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
