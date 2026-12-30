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
extern int func_ov020_021edb44(Ov020Effect *effect);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);

int Ov020_StartOptionalLifePointCost(Ov020Effect *effect, Ov020Effect *previous) {
    int result = Ov020_StartOptionalActivation(effect, previous);

    if (result == 1) {
        Ov020_QueueLoseLifePointsAsCost(effect->player, func_ov020_021edb44(effect));
    }
    return result;
}
