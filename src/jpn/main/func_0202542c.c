typedef unsigned short u16;

typedef struct {
    void *unk0;
    char pad4[0x1c6];
    u16 unk1ca_0 : 1;
    u16 unk1ca_1 : 1;
    u16 unk1ca_2 : 1;
} ScriptSprite;

extern int func_020250e8(ScriptSprite *sprite);
extern int func_02024b9c(ScriptSprite *sprite);

int func_0202542c(ScriptSprite *sprite) {
    if (sprite->unk1ca_0 && sprite->unk1ca_1) {
        if (sprite->unk1ca_2) {
            func_020250e8(sprite);
        } else {
            func_02024b9c(sprite);
        }
    }
    return 1;
}
