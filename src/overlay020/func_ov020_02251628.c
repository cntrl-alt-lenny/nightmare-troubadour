typedef struct Ov020Effect Ov020Effect;

typedef struct {
    unsigned int card;
    int (*function)(Ov020Effect *effect, Ov020Effect *previous);
} CardFunctionEntry;

extern const CardFunctionEntry gOv020_AiBattleCards[4];
extern int func_ov020_02251a84(int player, const CardFunctionEntry *rule);

int func_ov020_02251628(int player) {
    unsigned int i;
    const CardFunctionEntry *rule;

    for (i = 0, rule = gOv020_AiBattleCards; i < 4; i++, rule++) {
        if (func_ov020_02251a84(player, rule) != 0) {
            return 1;
        }
    }
    return 0;
}
