typedef unsigned int u32;
typedef unsigned short u16;

typedef struct ScriptObjectState {
    u32 *pc;
    int timer;
    char pad8[0x40];
    u32 *events[4];
    u32 *stack[4];
} ScriptObjectState;

typedef struct ScriptBranch {
    u32 word;
    u32 *targets[1];
} ScriptBranch;

extern int ScriptObject_ReadOperand(ScriptObjectState *object, int mode, int operand);
extern int ScriptObject_WriteLocalValue(ScriptObjectState *object, int index, u32 value);
extern int func_020202fc(int index, int value);
extern int func_0202010c(ScriptObjectState *object, int operation, int index, int value);
extern int Script_GetSharedValue(int index);
extern int func_0201ee04(void *object, u32 *script);
extern int Script_SetRequestFlags(int request);
extern int ScriptObject_Compare(ScriptObjectState *object, u32 flags, int index, int right);

int func_02020324(ScriptObjectState *object) {
    int stop = 0;
    int finished = 0;
    u32 *start = object->pc;
    int target, destination, branch;
    u32 word;
    int i;
    int value;

    while (!stop && !finished) {
        word = *object->pc;
        switch (word >> 24) {
        case 0x12:
            object->pc++;
            break;
        case 0xf0:
            stop = 1;
            break;
        case 0x10:
            for (i = 0; i < 4; i++) {
                if (!object->stack[i]) {
                    break;
                }
            }
            object->stack[i] = object->pc + 2;
            object->pc = (u32 *)object->pc[1];
            break;
        case 0x11:
            for (i = 3; i >= 0; i--) {
                if (object->stack[i]) {
                    break;
                }
            }
            object->pc = object->stack[i];
            object->stack[i] = 0;
            break;
        case 0xf2:
            if (object->timer < ScriptObject_ReadOperand(object, (word >> 16) & 0xff, word & 0xffff)) {
                stop = 1;
            } else {
                object->pc++;
            }
            break;
        case 0xf5:
            target = (word >> 16) & 0xff;
            if (target >= 0x20) {
                ScriptObject_WriteLocalValue(object, target - 0x20, word & 0xffff);
            } else if (target < 0x1c) {
                func_020202fc(target, word & 0xffff);
            }
            object->pc++;
            break;
        case 0xf6: {
            int source;

            destination = (word >> 16) & 0xff;
            source = word & 0xff;
            if (destination >= 0x20) {
                ScriptObject_WriteLocalValue(object, destination - 0x20,
                    ScriptObject_ReadOperand(object, 1, source));
            } else if (destination < 0x1c) {
                func_020202fc(destination, ScriptObject_ReadOperand(object, 1, source));
            }
            object->pc++;
            break;
        }
        case 0xf7: {
            value = (short)ScriptObject_ReadOperand(object, (word >> 16) & 0xff,
                object->pc[1] & 0xffff);

            func_0202010c(object, (word >> 8) & 0xff, word & 0xff, value);
            object->pc += 2;
            break;
        }
        case 0xf8:
            object->pc = (u32 *)object->pc[1];
            break;
        case 0xf9: {
            int source, count;

            branch = (word >> 16) & 0xff;
            source = (word >> 8) & 0xff;
            count = word & 0xff;
            value = Script_GetSharedValue(source);
            if (source >= 0x20) {
                break;
            }
            if (value < 0) {
                stop = 1;
                break;
            }
            if (value >= count) {
                object->pc += count + 1;
                break;
            }
            switch (branch) {
            case 0:
                object->pc = ((ScriptBranch *)object->pc)->targets[value];
                break;
            case 1:
                for (i = 0; i < 4; i++) {
                    if (!object->stack[i]) {
                        break;
                    }
                }
                object->stack[i] = object->pc + count + 1;
                object->pc = ((ScriptBranch *)object->pc)->targets[value];
                break;
            case 2:
                func_0201ee04(0, ((ScriptBranch *)object->pc)->targets[value]);
                Script_SetRequestFlags(8);
                stop = 1;
                break;
            }
            break;
        }
        case 0xfa: {
            value = (short)ScriptObject_ReadOperand(object, (word >> 16) & 0xff,
                object->pc[1] & 0xffff);

            if (!ScriptObject_Compare(object, (word >> 8) & 0xff, word & 0xff, value)) {
                stop = 1;
            } else {
                object->pc += 2;
            }
            break;
        }
        case 0xfb: {
            int timeout;

            value = (short)ScriptObject_ReadOperand(object, (word >> 16) & 0xff,
                object->pc[1] & 0xffff);
            timeout = (object->pc[1] >> 16) & 0xffff;

            if (ScriptObject_Compare(object, (word >> 8) & 0xff, word & 0xff, value)) {
                object->pc = (u32 *)object->pc[2];
            } else if (object->timer < timeout) {
                stop = 1;
            } else {
                object->pc += 3;
            }
            break;
        }
        case 0xfc:
            for (i = 0; i < 4; i++) {
                if (object->pc == object->events[i] || !object->events[i]) {
                    break;
                }
            }
            if (i != 4) {
                object->events[i] = object->pc;
            }
            object->pc += 3;
            break;
        case 0xfd:
            for (i = 0; i < 4; i++) {
                object->events[i] = 0;
            }
            object->pc++;
            break;
        case 0xfe:
            object->pc++;
            func_0201ee04(0, (u32 *)*object->pc);
            Script_SetRequestFlags(8);
            stop = 1;
            break;
        case 0xff:
            switch (ScriptObject_ReadOperand(object, (word >> 16) & 0xff, word & 0xffff)) {
            case 0:
                Script_SetRequestFlags(1);
                break;
            case 1:
                Script_SetRequestFlags(2);
                break;
            case 2:
                Script_SetRequestFlags(4);
                break;
            }
            object->pc++;
            stop = 1;
            finished = 1;
            break;
        default:
            finished = 1;
            break;
        }
        if (object->pc != start) {
            object->timer = 0;
        }
    }
    return stop;
}
