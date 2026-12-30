typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    char pad0[0xc];
    short slot;
    u8 unkE;
    u8 flags;
} ScriptMotion;

typedef struct {
    const void *unk0;
    char pad4[0xb4];
    ScriptMotion motion;
    char padC8[6];
    u16 active : 1;
    u16 visible : 1;
    u16 unkCE_2 : 1;
    u16 unkCE_3 : 13;
} ScriptBackground;

extern int func_02023ef4(ScriptBackground *background);
extern int Script_FreeMotionSlot(int slot);

int func_020240d8(ScriptBackground *background) {
    u8 *motionFlags;

    background->visible = 0;
    func_02023ef4(background);
    motionFlags = &background->motion.flags;
    if (background->motion.slot >= 0) {
        Script_FreeMotionSlot(background->motion.slot);
        background->motion.slot = -1;
        *motionFlags &= ~1;
    }
    background->active = 0;
    return 1;
}
