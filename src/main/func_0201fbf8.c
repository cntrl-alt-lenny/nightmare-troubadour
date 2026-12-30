typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ScriptMotionCommand {
    u32 durationAndMode;
    u32 xy;
    u32 z;
} ScriptMotionCommand;

typedef struct ScriptObjectState {
    ScriptMotionCommand *pc;
} ScriptObjectState;

typedef struct ScriptVec {
    int x;
    int y;
    int z;
} ScriptVec;

typedef struct ScriptMotion {
    ScriptVec from;
    short slot;
    char kind;
    u8 active : 1;
} ScriptMotion;

typedef void (*ScriptMotionFunction)(int time, int duration, ScriptMotion *motion,
    ScriptVec *target, ScriptVec *result);

extern ScriptMotionFunction data_0206997c[];

extern int func_02020314(void);
extern int func_0201ffa4(int startFrame);
extern ScriptMotionCommand **func_0201fec4(int index, int *startFrame);
extern int func_0201ff04(int slot, int *src, int count);
extern int ScriptObject_ReadOperand(ScriptObjectState *object, int mode, int operand);
extern int Script_FreeMotionSlot(int slot);

int func_0201fbf8(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value) {
    int active = 0;
    int duration;
    int now;
    ScriptVec target;
    ScriptVec result;
    int start;

    now = func_02020314();
    target.x = (short)ScriptObject_ReadOperand(object, (object->pc->durationAndMode >> 20) & 15,
        object->pc->xy & 0xffff) << 4;
    target.y = (short)ScriptObject_ReadOperand(object, (object->pc->durationAndMode >> 20) & 15,
        (object->pc->xy >> 16) & 0xffff) << 4;
    target.z = (short)ScriptObject_ReadOperand(object, (object->pc->durationAndMode >> 20) & 15,
        object->pc->z & 0xffff) << 4;
    duration = (short)object->pc->durationAndMode;
    if (duration == 0) {
        if (motion->active) {
            Script_FreeMotionSlot(motion->slot);
            motion->slot = -1;
            motion->active = 0;
        }
        if (motion->kind == 1) {
            target.x = 0;
            target.y = 0;
            target.z = 0;
        }
        motion->from = target;
        *value = target;
        object->pc++;
        return 0;
    }
    switch ((object->pc->durationAndMode >> 16) & 15) {
    case 2:
        if (motion->active) {
            Script_FreeMotionSlot(motion->slot);
            motion->slot = -1;
            motion->active = 0;
        }
        object->pc++;
        break;
    case 0:
        if (motion->active) {
            active = 1;
        } else {
            if (motion->slot < 0) {
                motion->slot = func_0201ffa4(now);
            }
            func_0201fec4(motion->slot, &start);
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
                motion->active = 0;
                object->pc++;
            } else {
                data_0206997c[motion->kind](now - start, duration, motion, &target, &result);
                *value = result;
                active = 1;
            }
        }
        break;
    case 1:
        if (motion->active) {
            active = 1;
        } else {
            motion->slot = func_0201ffa4(func_02020314());
            func_0201ff04(motion->slot, (int *)&object->pc, 1);
            motion->active = 1;
            object->pc++;
        }
        break;
    }
    return active;
}
