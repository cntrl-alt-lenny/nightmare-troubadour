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
    u16 sendToGrave : 1;
    u16 unk4_4 : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern void func_ov020_021d66d0(int player, u16 equip, u16 target);

int Ov020_ResolveBlastWithChain(Ov020Effect *effect) {
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->index * 2 +
            func_ov020_021ca8b8(effect->player, effect->slot)->player) {
        return 0;
    }
    if (effect->effectNegated) {
        effect->sendToGrave = 1;
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        int target = Ov020_GetTargetSlot(effect, 0);

        if (Ov020_EffectStillFitsSlot(effect, target & 0xff, ((u16)target >> 8) & 0xff) != 0) {
            func_ov020_021d66d0(effect->player,
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)), (u16)target);
            return 0;
        }
    }
    effect->sendToGrave = 1;
    return 0;
}
