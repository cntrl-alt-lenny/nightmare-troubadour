typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
} Ov020Effect;

extern int Ov020_ResolveLifePointChanges(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveChangeSidesOrLifePoints(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->event == 2) {
        return Ov020_ResolveLifePointChanges(effect, previous);
    }
    Ov020_QueueRemoveSlotEffect(effect->player, effect->slot, effect->id, 1);
    Ov020_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 5, 1 - effect->player);
    return 0;
}
