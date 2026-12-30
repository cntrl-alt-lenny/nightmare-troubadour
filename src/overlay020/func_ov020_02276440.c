typedef struct {
    void *script;
    int effectId;
} Ov020SpriteEffect;

typedef struct {
    Ov020SpriteEffect slots[16];
    int unk80;
} Ov020SpriteEffects;

void func_ov020_02276440(Ov020SpriteEffects *effects) {
    int i;
    Ov020SpriteEffect *slot = effects->slots;

    for (i = 0; i < 16; i++) {
        slot->script = 0;
        slot->effectId = 0;
        slot++;
    }
    effects->unk80 = 0;
}
