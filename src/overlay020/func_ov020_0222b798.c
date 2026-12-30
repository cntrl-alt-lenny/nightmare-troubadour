typedef unsigned char u8;

typedef struct Ov020Effect Ov020Effect;

typedef struct {
    u8 pad0[8];
    int (*unk8)(Ov020Effect *effect, int player, int slot);
    int (*unkc)(Ov020Effect *effect, Ov020Effect *context);
} CardEffect;

typedef struct {
    u8 pad0[0x484];
    Ov020Effect *unk484;
    u8 pad488[0x34];
    int unk4bc;
} UnkState;

extern UnkState data_ov020_02280274;

extern const CardEffect *Ov020_FindEffectRecord(Ov020Effect *effect);

int func_ov020_0222b798(Ov020Effect *effect, Ov020Effect *context) {
    const CardEffect *record;
    Ov020Effect *saved;
    int player, slot;

    record = Ov020_FindEffectRecord(effect);
    if (record != 0) {
        saved = data_ov020_02280274.unk484;
        if (record->unkc != 0) {
            int result;

            data_ov020_02280274.unk484 = effect;
            result = record->unkc(effect, context);
            data_ov020_02280274.unk484 = saved;
            if (result == 0) {
                return 0;
            }
            if (result > 1) {
                return 1;
            }
        }
        data_ov020_02280274.unk4bc = 0;
        if (record->unk8 != 0) {
            data_ov020_02280274.unk484 = effect;
            for (player = 0; player < 2; player++) {
                for (slot = 0; slot <= 10; slot++) {
                    if (record->unk8(effect, player, slot)) {
                        data_ov020_02280274.unk484 = saved;
                        return 1;
                    }
                }
            }
            data_ov020_02280274.unk484 = saved;
            return 0;
        }
    }
    return 1;
}
