typedef unsigned char u8;

typedef struct Ov020Effect Ov020Effect;

typedef struct {
    unsigned int card;
    int (*resolve)(Ov020Effect *effect, Ov020Effect *previous);
    int (*fitsSlot)(Ov020Effect *effect, int player, int slot);
    int (*canActivate)(Ov020Effect *effect, Ov020Effect *context);
    void *start;                    /* functions that are not called here */
    void *choose;
} CardEffect;

typedef struct {
    u8 pad0[0x4bc];
    int unk4bc;
} UnkState;

extern UnkState data_ov020_02280274;
extern const CardEffect *Ov020_FindEffectRecord(Ov020Effect *effect);

int Ov020_CountFittingSlots(Ov020Effect *effect) {
    int count = 0;
    const CardEffect *record = Ov020_FindEffectRecord(effect);
    int player;
    int slot;

    data_ov020_02280274.unk4bc = 0;
    if (record != 0 && record->fitsSlot != 0) {
        for (player = 0; player < 2; player++) {
            for (slot = 0; slot <= 10; slot++) {
                if (record->fitsSlot(effect, player, slot)) {
                    count++;
                }
            }
        }
    }
    return count;
}
