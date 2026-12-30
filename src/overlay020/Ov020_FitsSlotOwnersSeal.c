typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 18;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
/* Empty parameter list: the function takes (player, slot), but this caller also passes the effect's id. */
extern int Ov020_CanChangeControl(int player, int slot, int unused);
extern int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);

int Ov020_FitsSlotOwnersSeal(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->unk0 == 0) {
        return 0;
    }
    if (player == Ov020_GetSlot(player, slot)->unk0_13) {
        return 0;
    }
    if (Ov020_CanChangeControl(player, slot, effect->id) == 0) {
        return 0;
    }
    return Ov020_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
