typedef struct Ov020Effect Ov020Effect;

typedef struct {
    unsigned int card;
    int (*function)(Ov020Effect *effect, Ov020Effect *previous);
} CardFunctionEntry;

extern const CardFunctionEntry gOv020_AiCardRules[0x8b];
extern int func_ov020_02251a84(int player, const CardFunctionEntry *rule);

int func_ov020_02251674(int player) {
    unsigned int i;

    for (i = 0; i < 0x8b; i++) {
        if (func_ov020_02251a84(player, &gOv020_AiCardRules[i])) {
            return 1;
        }
    }
    return 0;
}
