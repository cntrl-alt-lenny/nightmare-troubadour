typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;

typedef struct {
    void *unk0;
    char pad4[0x1bc];
    s16 unk1c0;
    char pad1c2;
    u8 unk1c3;
    char pad1c4[6];
    u16 unk1ca_0 : 1;
    u16 unk1ca_1 : 1;
    u16 unk1ca_2 : 1;
} ScriptSprite;

extern int Script_FreeMotionSlot(int slot);

int func_020253c8(ScriptSprite *sprite) {
    u8 *flags = &sprite->unk1c3;

    if (sprite->unk1c0 >= 0) {
        Script_FreeMotionSlot(sprite->unk1c0);
        sprite->unk1c0 = -1;
        *flags &= ~1;
    }
    sprite->unk1ca_0 = 0;
    return 1;
}
