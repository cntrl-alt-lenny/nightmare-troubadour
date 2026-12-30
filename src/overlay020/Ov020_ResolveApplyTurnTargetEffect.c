typedef unsigned short u16;

typedef struct {
    u16 id;
} Ov020Effect;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveApplyTurnTargetEffect(Ov020Effect *effect) {
    int target;

    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov020_QueueAddSlotEffect(player, slot, effect->id, 1, 0);
        }
    }
    return 0;
}
