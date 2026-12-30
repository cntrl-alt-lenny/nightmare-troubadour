typedef struct Ov020Effect Ov020Effect;

typedef struct {
    unsigned int card;
    int (*resolve)(Ov020Effect *effect, Ov020Effect *previous);
    int (*fitsSlot)(Ov020Effect *effect, int player, int slot);
    int (*canActivate)(Ov020Effect *effect, Ov020Effect *context);
    void *start;                    /* functions that are not called here */
    void *choose;
} CardEffect;

extern const CardEffect *Ov020_FindEffectRecord(Ov020Effect *effect);

int Ov020_RunCanActivateTest(Ov020Effect *effect, Ov020Effect *context) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);

    if (record != 0 && record->canActivate != 0) {
        return record->canActivate(effect, context);
    }
    return 1;
}
