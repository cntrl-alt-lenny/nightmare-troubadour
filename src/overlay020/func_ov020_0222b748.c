typedef struct Ov020Effect Ov020Effect;

typedef int CardFunction(Ov020Effect *effect, Ov020Effect *previous);

typedef struct {
    unsigned int card;
    CardFunction *resolve;
    void *fitsSlot;                 /* functions that are not called here */
    void *canActivate;
    CardFunction *start;
    void *choose;
} CardEffect;

extern const CardEffect *Ov020_FindEffectRecord(Ov020Effect *effect);

int func_ov020_0222b748(Ov020Effect *effect, Ov020Effect *previous) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);

    if (record != 0 && record->start != 0) {
        return record->start(effect, previous);
    }
    return 1;
}
