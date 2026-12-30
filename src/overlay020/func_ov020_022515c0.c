typedef struct Ov020Effect Ov020Effect;

typedef struct {
    unsigned int card;
    int (*function)(Ov020Effect *effect, Ov020Effect *previous);
} CardFunctionEntry;

extern const CardFunctionEntry gOv020_AiMainPhaseOneCards[0x61];
extern int Card_IsMonster(int id);
extern int func_ov020_0224a474(int player, const CardFunctionEntry *entry, Ov020Effect *previous);

int func_ov020_022515c0(int player) {
    unsigned int i;

    for (i = 0; i < 0x61; i++) {
        if (Card_IsMonster(gOv020_AiMainPhaseOneCards[i].card)) {
            if (func_ov020_0224a474(player, &gOv020_AiMainPhaseOneCards[i], 0)) {
                return 1;
            }
        }
    }
    return 0;
}
