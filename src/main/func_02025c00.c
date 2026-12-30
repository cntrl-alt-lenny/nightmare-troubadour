typedef unsigned short u16;

typedef struct {
    void *unk0;
    char pad4[0x1c6];
    u16 unk1ca_0 : 1;
    u16 unk1ca_1 : 1;
    u16 unk1ca_2 : 1;
} ScriptSprite;

extern int func_020253c8(ScriptSprite *sprite);
extern int func_02024f4c(ScriptSprite *sprite);

int func_02025c00(ScriptSprite *sprite) {
    if (sprite->unk0 == 0) {
        return 0;
    }
    if (sprite->unk1ca_2) {
        func_020253c8(sprite);
    } else {
        func_02024f4c(sprite);
    }
    sprite->unk0 = 0;
    return 1;
}
