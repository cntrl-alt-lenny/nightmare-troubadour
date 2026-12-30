typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 unk6;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Unk_021ca8b8;

extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern u16 func_ov020_021bc6d8(int player, int slot, int requireActive);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsUnion(int id);
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_FindFreeSpellZone(int player);

int Ov020_AiRepliesWithFormationUnion(Ov020Effect *effect, Ov020Effect *previous) {
    int slot;
    int target;
    int attached;

    if (!previous) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    if (previous->targetCount == 1) {
        target = Ov020_GetTargetSlot(previous, 0);
        slot = (u8)((u16)target >> 8);
        if ((target & 0xff) != effect->player) {
            return 0;
        }
        attached = func_ov020_021bc6d8(effect->player, slot, 0);
        if (attached != 0xffff && (attached & 0xff) == effect->player) {
            slot = (u8)((u16)attached >> 8);
        }
        if (Card_IsUnion(func_ov020_021ca8b8(effect->player, slot)->id)) {
            if (slot >= 5) {
                effect->targets[2] = 2;
                if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, previous) &&
                        Ov020_EffectFitsSlot(effect, effect->player, slot)) {
                    return 1;
                }
            } else {
                effect->targets[2] = 1;
                if (Ov020_FindFreeSpellZone(effect->player) >= 0 &&
                        Ov020_EffectFitsSlot(effect, effect->player, slot)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
