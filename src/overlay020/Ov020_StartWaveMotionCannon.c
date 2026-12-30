typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 pad4[2];
    u16 targets[2];
} Ov020Effect;

extern int func_ov020_021bdaa4(int player, int slot);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);

int Ov020_StartWaveMotionCannon(Ov020Effect *effect) {
    effect->targets[1] = func_ov020_021bdaa4(effect->player, effect->slot);
    Ov020_SendSlotToGrave(effect, effect->player, effect->slot);
    return 1;
}
