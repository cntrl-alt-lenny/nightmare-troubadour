typedef unsigned int u32;

typedef struct {
    char pad0[0x110];
    u32 unk110;
} AnimationSet;

typedef struct {
    char pad0[0x94];
    AnimationSet unk94;
} ScriptSprite;

int func_02024c6c(ScriptSprite *sprite, int index, int on) {
    AnimationSet *set = &sprite->unk94;

    if (index < 0) {
        set->unk110 = on ? ~0u : 0;
    } else if (on) {
        set->unk110 |= 1 << index;
    } else {
        set->unk110 &= ~(1 << index);
    }
    return 1;
}
