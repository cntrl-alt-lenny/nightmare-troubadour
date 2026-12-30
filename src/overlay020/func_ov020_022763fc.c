typedef struct Script Script;

typedef struct {
    Script *script;
    int effectId;
} Ov020SpriteEffect;

extern int func_0201edf0(Script *script);

void func_ov020_022763fc(Ov020SpriteEffect *slot) {
    int i;

    for (i = 0; i < 16; i++, slot++) {
        if (slot->script != 0) {
            if (func_0201edf0(slot->script) == 0) {
                slot->script = 0;
                slot->effectId = 0;
            }
        }
    }
}
