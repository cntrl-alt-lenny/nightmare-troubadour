typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern void Ov020_BeginEventGroup(void);
extern int Ov020_TryDestroySlot(Ov020Effect *effect, int player, int slot);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveStampingDestruction(Ov020Effect *effect) {
    int location;

    if (Ov020_IsTargetStillThere(effect, 0, &location) != 0) {
        int player = location & 0xff;
        int slot = ((u16)location >> 8) & 0xff;
        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov020_BeginEventGroup();
            if (Ov020_TryDestroySlot(effect, player, slot) != 0) {
                Ov020_DealEffectDamage(effect, player, 500);
            }
            Ov020_EndEventGroup();
        }
    }
    return 0;
}
