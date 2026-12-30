typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4;
    u16 unk6;
    u16 targets[4];
} Ov020Effect;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveEnemyController(Ov020Effect *effect) {
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        int target = Ov020_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            switch (effect->targets[2]) {
            case 1:
                Ov020_TryChangePosition(effect, player, slot, 0, 1);
                return 0;
            case 2:
                Ov020_QueueAddSlotEffect(player, slot, effect->id, 1, effect->player);
                return 0;
            }
        }
    }
    return 0;
}
