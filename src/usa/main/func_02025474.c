typedef unsigned short u16;

typedef struct {
    void *unk0;
    char pad4[0x1c6];
    u16 unk1ca_0 : 1;
    u16 unk1ca_1 : 1;
    u16 unk1ca_2 : 1;
} ScriptSprite;

extern int func_02025130(ScriptSprite *sprite);
extern int func_02024be4(ScriptSprite *sprite);

int func_02025474(ScriptSprite *sprite) {
    if (sprite->unk1ca_0 && sprite->unk1ca_1) {
        if (sprite->unk1ca_2) {
            func_02025130(sprite);
        } else {
            func_02024be4(sprite);
        }
    }
    return 1;
}
