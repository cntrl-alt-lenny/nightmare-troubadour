typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    char pad0[0xc];
    short slot;
    u8 unkE;
    u8 flags;
} ScriptMotion;

typedef struct {
    char pad0[0x100];
    ScriptMotion motions[6];
    char pad160[6];
    u16 active : 1;
    u16 unk166_1 : 15;
} ScriptModel;

extern int Script_FreeMotionSlot(int slot);

int func_02022d0c(ScriptModel *model) {
    int i;
    u8 *motionFlags = &model->motions[0].flags;

    for (i = 0; i < 6; i++, motionFlags += sizeof(ScriptMotion)) {
        if (model->motions[i].slot >= 0) {
            Script_FreeMotionSlot(model->motions[i].slot);
            model->motions[i].slot = -1;
            *motionFlags &= ~1;
        }
    }
    model->active = 0;
    return 1;
}
