typedef unsigned char u8;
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

typedef struct {
    u8 pad0[0x4bc];
    int unk4bc;
} UnkState;

extern UnkState data_ov020_02280274;
extern const CardEffect *Ov020_FindEffectRecord(Ov020Effect *effect);

int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);

    if (record != 0 && record->fitsSlot != 0) {
        data_ov020_02280274.unk4bc = 0;
        return record->fitsSlot(effect, player, slot);
    }
    return 1;
}
