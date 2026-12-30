typedef unsigned char u8;
typedef struct Ov020Effect Ov020Effect;

typedef struct {
    unsigned int card;
    int (*resolve)(Ov020Effect *effect, Ov020Effect *previous);
    int (*fitsSlot)(Ov020Effect *effect, int player, int slot);
    void *canActivate;              /* functions that are not called here */
    void *start;
    void *choose;
} CardEffect;

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

typedef struct {
    u8 pad0[0x4bc];
    int unk4bc;
} UnkState;

extern UnkState data_ov020_02280274;
extern const CardEffect *Ov020_FindEffectRecord(Ov020Effect *effect);
extern int func_ov020_0222ba00(Ov020Effect *effect, Ov020SlotTest test);

int Ov020_GetFittingSlots(Ov020Effect *effect) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);
    int result;

    if (record != 0 && record->fitsSlot != 0) {
        data_ov020_02280274.unk4bc = 1;
        result = func_ov020_0222ba00(effect, record->fitsSlot);
        data_ov020_02280274.unk4bc = 0;
        return result;
    }
    return -1;
}
