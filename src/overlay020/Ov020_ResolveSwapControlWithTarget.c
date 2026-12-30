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
    u16 unk4_3 : 2;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
/* Empty list: the callers pass the card id as a third argument, the definition takes only two. */
extern int func_ov020_021c05c8(int player, int slot, int unused);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern void func_ov020_021d54d8(int player, u16 first, u16 second);

int Ov020_ResolveSwapControlWithTarget(Ov020Effect *effect) {
    int target;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->copyLow
            + func_ov020_021ca8b8(effect->player, effect->slot)->copyHigh * 2) {
        return 0;
    }
    if (func_ov020_021ca8b8(effect->player, effect->slot)->unkC == 0) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        int player = effect->player;
        int slot = effect->slot;
        int other = target & 0xff;
        int otherSlot = ((u16)target >> 8) & 0xff;

        if (player != other && func_ov020_021c05c8(player, slot, effect->id) != 0
                && func_ov020_021c05c8(other, otherSlot, effect->id) != 0) {
            Ov020_QueueRemoveSlotEffect(player, slot, effect->id, 1);
            Ov020_QueueRemoveSlotEffect(other, otherSlot, effect->id, 1);
            Ov020_QueueAddSlotEffect(player, slot, effect->id, 5, other);
            Ov020_QueueAddSlotEffect(other, otherSlot, effect->id, 5, player);
            func_ov020_021d54d8(player, (u16)((u8)player | ((u8)slot << 8)),
                    (u16)((u8)other | ((u8)otherSlot << 8)));
        }
    }
    return 0;
}
