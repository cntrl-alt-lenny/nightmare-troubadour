typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    short slot;
    u8 unk2;
    u8 active : 1;
    u8 unk3_1 : 7;
} ScriptMotion;

typedef struct {
    const void *unk0;
    char pad4[0xc0];
    ScriptMotion motion;
    char padC8[6];
    u16 active : 1;
    u16 visible : 1;
    u16 unkCE_2 : 1;
    u16 unkCE_3 : 13;
} ScriptBackground;

extern int func_020240d8(ScriptBackground *background);

int func_02024b6c(ScriptBackground *background) {
    if (background->unk0 == 0) {
        return 0;
    }
    if (background->unkCE_2) {
        func_020240d8(background);
    }
    background->unk0 = 0;
    return 1;
}
