typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

extern int Ov020_StartOptionalActivation(Ov020Effect *effect, Ov020Effect *previous);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_StartOptionalExtraAttack(Ov020Effect *effect, Ov020Effect *previous) {
    int result = Ov020_StartOptionalActivation(effect, previous);

    if (result == 1) {
        Ov020_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 2, 0);
    }
    return result;
}
