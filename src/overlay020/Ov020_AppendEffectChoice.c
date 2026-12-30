typedef unsigned short u16;

typedef struct {
    char pad0[4];
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020Effect;

void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value) {
    if (effect == 0) {
        return;
    }
    effect->targets[effect->choiceCount] = value;
    effect->choiceCount++;
}
