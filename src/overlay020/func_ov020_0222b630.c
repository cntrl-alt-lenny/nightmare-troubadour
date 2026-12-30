typedef struct Ov020Effect Ov020Effect;

typedef int CardFunction();

typedef struct {
    unsigned int card;
    CardFunction *resolve;
    CardFunction *fitsSlot;
    CardFunction *canActivate;
    CardFunction *start;
    CardFunction *choose;
} CardEffect;

extern const CardEffect *Ov020_FindEffectRecord(Ov020Effect *effect);

int func_ov020_0222b630(Ov020Effect *effect, Ov020Effect *previous) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);

    if (record != 0 && record->resolve != 0) {
        return record->resolve(effect, previous);
    }
    return 0;
}
