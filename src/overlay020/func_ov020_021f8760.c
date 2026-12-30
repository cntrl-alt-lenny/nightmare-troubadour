typedef unsigned short u16;

typedef struct {
    u16 card;
    u16 player : 1;
} Ov020Effect;

extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov020_CanSpecialSummon(int player);

int func_ov020_021f8760(Ov020Effect *effect) {
    if (Ov020_CountListableCards(1 - effect->player, effect->card, 0) != 0
        && Ov020_CountFreeMonsterZonesFor(effect, 1 - effect->player) > 0
        && Ov020_CanSpecialSummon(1 - effect->player) != 0) {
        return 1;
    }
    return 0;
}
