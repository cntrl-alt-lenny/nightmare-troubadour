typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern int Ov020_FindFreeSpellZone(int player);
extern void func_ov020_021d74d4(Ov020Effect *effect, int player, int slot, int toPlayer, int toSlot);
extern void func_ov020_021d6554(int player, u16 source, u16 target, int kind);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveEquipTargetToSelf(Ov020Effect *effect) {
    int location;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &location) != 0) {
        int player = location & 0xff;
        int slot = ((u16)location >> 8) & 0xff;
        int freeSlot = Ov020_FindFreeSpellZone(effect->player);

        if (func_ov020_021ca8b8(effect->player, effect->slot)->id != 0
                && func_ov020_021ca8b8(effect->player, effect->slot)->unkC != 0
                && freeSlot >= 0) {
            func_ov020_021d74d4(effect, player, slot, 1 - player, freeSlot);
            func_ov020_021d6554(effect->player,
                    (u16)((u8)effect->player | ((u8)freeSlot << 8)),
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)), 13);
        } else {
            Ov020_SendSlotToGrave(effect, player, slot);
        }
    }
    return 0;
}
