#include "../game/script_objects.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef void (*ScriptMotionFunction)(int time, int duration, ScriptMotion *motion,
    ScriptVec *target, ScriptVec *result);

extern ScriptMotionFunction data_02068d3c[];

extern int func_0202016c(void);
extern int func_0201fdfc(int startFrame);
extern ScriptMotionCommand **func_0201fd1c(int index, int *startFrame);
extern int func_0201fd5c(int slot, int *src, int count);
extern int ScriptObject_ReadOperand(ScriptObjectState *object, int mode, int operand);
extern int Script_FreeMotionSlot(int slot);

int func_0201fa50(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value) {
    int active = 0;
    int duration;
    int now;
    ScriptVec target;
    ScriptVec result;
    int start;

    now = func_0202016c();
    target.x = (short)ScriptObject_ReadOperand(object, (object->motionCommand->durationAndMode >> 20) & 15,
        object->motionCommand->xy & 0xffff) * 16;
    target.y = (short)ScriptObject_ReadOperand(object, (object->motionCommand->durationAndMode >> 20) & 15,
        (object->motionCommand->xy >> 16) & 0xffff) * 16;
    target.z = (short)ScriptObject_ReadOperand(object, (object->motionCommand->durationAndMode >> 20) & 15,
        object->motionCommand->z & 0xffff) * 16;
    duration = (short)object->motionCommand->durationAndMode;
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
        object->motionCommand++;
        return 0;
    }
    switch ((object->motionCommand->durationAndMode >> 16) & 15) {
    case 2:
        if (motion->active) {
            Script_FreeMotionSlot(motion->slot);
            motion->slot = -1;
            motion->active = 0;
        }
        object->motionCommand++;
        break;
    case 0:
        if (motion->active) {
            active = 1;
        } else {
            if (motion->slot < 0) {
                motion->slot = func_0201fdfc(now);
            }
            func_0201fd1c(motion->slot, &start);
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
                object->motionCommand++;
            } else {
                data_02068d3c[motion->kind](now - start, duration, motion, &target, &result);
                *value = result;
                active = 1;
            }
        }
        break;
    case 1:
        if (motion->active) {
            active = 1;
        } else {
            motion->slot = func_0201fdfc(func_0202016c());
            func_0201fd5c(motion->slot, (int *)&object->pc, 1);
            motion->active = 1;
            object->motionCommand++;
        }
        break;
    }
    return active;
}
