typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 pad2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 2;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveMaskOfDispel(Ov020Effect *effect) {
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->index * 2
            + func_ov020_021ca8b8(effect->player, effect->slot)->player) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        int target = Ov020_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        /* The original makes this call and ignores its result. */
        func_ov020_021ca8b8(player, slot);
        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov020_QueueAddSlotEffect(player, slot,
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)), 6, 0);
            return 0;
        }
    }
    return 0;
}
