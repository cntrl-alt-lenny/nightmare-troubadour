typedef unsigned short u16;

typedef struct Ov020Effect {
    u16 unk0;
    u16 player : 1;
} Ov020Effect;

extern int func_ov020_021ed83c(Ov020Effect *effect);
extern void Ov020_RequestDiscardAsCost(int player, int count, int monstersOnly, int spellsOnly);

int Ov020_StartDiscardCost(Ov020Effect *effect) {
    int count = func_ov020_021ed83c(effect);
    if (count > 0) {
        Ov020_RequestDiscardAsCost(effect->player, count, 0, 0);
    }
    return 1;
}
