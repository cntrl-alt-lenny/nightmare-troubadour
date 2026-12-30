typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);

int Ov020_CanActivateHumanWaveTactics(Ov020Effect *effect, Ov020Effect *context) {
    if (Ov020_SlotHasEffect(effect->player, 0xb, effect->id) == 0) {
        return 0;
    }
    return Ov020_CanActivateSpecialSummonWithFreeZone(effect, context);
}
