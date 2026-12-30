typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ScriptObjectState ScriptObjectState;

typedef struct ScriptVec {
    int x;
    int y;
    int z;
} ScriptVec;

typedef struct ScriptMotion {
    ScriptVec from;
    short slot;
    char kind;
    u8 flags;
} ScriptMotion;

typedef struct ScriptMotionCommand {
    u32 durationAndMode;
    u32 xy;
    u32 z;
} ScriptMotionCommand;

typedef void (*ScriptMotionFunction)(int time, int duration, ScriptMotion *motion,
    ScriptVec *target, ScriptVec *result);

extern ScriptMotionFunction data_0206997c[];

extern int func_02020314(void);
extern ScriptMotionCommand **func_0201fec4(int index, int *startFrame);
extern int ScriptObject_ReadOperand(ScriptObjectState *object, int mode, int operand);
extern int Script_FreeMotionSlot(int slot);

int func_0201fa80(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value) {
    int now;
    int start;
    ScriptVec target;
    ScriptVec result;
    ScriptMotionCommand **slot;
    int duration;
    ScriptMotionCommand *entry;

    now = func_02020314();
    slot = func_0201fec4(motion->slot, &start);
    if (slot == 0) {
        return 0;
    }
    entry = *slot;
    duration = (short)entry->durationAndMode;
    target.x = (short)ScriptObject_ReadOperand(object, (entry->durationAndMode >> 20) & 15,
        entry->xy & 0xffff) << 4;
    target.y = (short)ScriptObject_ReadOperand(object, (entry->durationAndMode >> 20) & 15,
        (entry->xy >> 16) & 0xffff) << 4;
    target.z = (short)ScriptObject_ReadOperand(object, (entry->durationAndMode >> 20) & 15,
        entry->z & 0xffff) << 4;
    if (duration >= 0) {
        if (now - start >= duration) {
            if (motion->kind == 1) {
                target.x = 0;
                target.y = 0;
                target.z = 0;
            }
            motion->from = target;
            *value = target;
            Script_FreeMotionSlot(motion->slot);
            motion->slot = -1;
            motion->flags &= ~1;
        } else {
            data_0206997c[motion->kind](now - start, duration, motion, &target, &result);
            *value = result;
        }
    }
    return 1;
}
