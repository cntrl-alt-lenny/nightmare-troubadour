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
    u16 unk6;
    u16 targets[3];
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
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021d3e44(int player, int slot, int value);

int Ov020_ResolveTheWingedDragonOfRa(Ov020Effect *effect) {
    switch (effect->targets[2]) {
    case 1:
        if (Ov020_IsTargetStillThere(effect, 0, 0)) {
            int packed = Ov020_GetTargetSlot(effect, 0);
            int player = packed & 0xff;
            int slot = ((u16)packed >> 8) & 0xff;

            if (Ov020_EffectStillFitsSlot(effect, player, slot)) {
                Ov020_RemoveSlotFromPlay(effect, player, slot, 2);
            }
        }
        return 0;
    case 2:
        if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->player
                + func_ov020_021ca8b8(effect->player, effect->slot)->index * 2) {
            return 0;
        }
        if (func_ov020_021ca8b8(effect->player, effect->slot)->unkC == 0) {
            return 0;
        }
        func_ov020_021d3e44(effect->player, effect->slot, effect->targets[0]);
        return 0;
    }
    return 0;
}
