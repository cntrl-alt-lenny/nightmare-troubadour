typedef unsigned char u8;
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

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_TryAddSlotEffect(Ov020Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6c50(int player, int slot);

int Ov020_ResolveMagiciansUnite(Ov020Effect *effect) {
    int targetPlayer, i, targetSlot;
    int target;

    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        target = Ov020_GetTargetSlot(effect, 0);
        targetPlayer = (u8)target;
        targetSlot = (u8)((u16)target >> 8);
        if (Ov020_EffectStillFitsSlot(effect, targetPlayer, targetSlot) != 0) {
            Ov020_TryAddSlotEffect(effect, targetPlayer, targetSlot, effect->id, 2, 1);
            for (i = 0; i <= 4; i++) {
                if (i != targetSlot && func_ov020_021ca8b8(effect->player, i)->id != 0
                        && func_ov020_021ca8b8(effect->player, i)->unkC != 0
                        && func_ov020_021ca8b8(effect->player, i)->unk8 == 0
                        && func_ov020_021c6c50(effect->player, i) == 0x12) {
                    Ov020_TryAddSlotEffect(effect, effect->player, i, effect->id, 2, 0);
                }
            }
        }
    }
    return 0;
}
