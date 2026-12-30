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

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_GetSlotSpellCounterCount(int player, int slot);
extern int Ov020_GetSpellCounterCost(Ov020Effect *effect);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int func_ov020_021c3a58(int player, int slot);

int Ov020_CanActivateSpendCountersAndTribute(Ov020Effect *effect) {
    int counters;
    int actingPlayer = effect->player ^ effect->swapPlayer;

    if (Ov020_CanSpecialSummon(actingPlayer) == 0) {
        return 0;
    }
    counters = Ov020_GetSlotSpellCounterCount(effect->player, effect->slot);
    if (counters < Ov020_GetSpellCounterCost(effect)) {
        return 0;
    }
    if (Ov020_CanTribute(actingPlayer, effect->player, effect->slot) == 0) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZonesFor(effect, actingPlayer) != 0 ||
            (effect->player == actingPlayer &&
            func_ov020_021c3a58(effect->player, effect->slot) != 0)) {
        return 1;
    }
    return 0;
}
