typedef unsigned short u16;

typedef struct {
    u16 id;
} Ov020Effect;

extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_TryAddSlotEffect(Ov020Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);

int Ov020_ResolveOwnersSeal(Ov020Effect *effect) {
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 4; slot++) {
            if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
                Ov020_TryAddSlotEffect(effect, player, slot, effect->id, 5, 0);
            }
        }
    }
    return 0;
}
