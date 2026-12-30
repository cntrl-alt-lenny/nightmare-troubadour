#include "game/script_state.h"

typedef struct {
    u32 *pc;
    int timer;
    char pad8[0x60];
} ScriptObjectStateView;

typedef struct {
    int x;
    int y;
    int z;
} ScriptVec;

typedef struct {
    ScriptVec from;
    short slot;
    char kind;
    u8 active : 1;
} ScriptMotion;

typedef struct {
    char *file;
    char pad4[4];
    int tileOffset;
    int paletteOffset;
    char pad10[0x10];
} ScriptBackgroundData;

typedef struct {
    ScriptObjectStateView state;
    ScriptBackgroundData data;
    char pad88[0x24];
    ScriptVec pos;
    ScriptMotion motion;
    short unkC8;
    short unkCA;
    char padCC[2];
    u16 active : 1;
    u16 visible : 1;
    u16 unkCE_2 : 1;
    u16 unkCE_3 : 13;
} ScriptBackground;

extern int func_02024138(void *background, void *data);
extern int func_020240d8(ScriptBackground *background);
extern int func_02023ef4(void *background);
extern int func_0201fbf8(ScriptObjectStateView *object, ScriptMotion *motion, ScriptVec *value);
extern int func_02023ddc(ScriptBackground *background);
extern int func_020202a8(int index);
extern int func_02024044(ScriptBackground *background);
extern int func_02020324(ScriptObjectState *object);
extern int func_0201fa80(ScriptObjectStateView *object, ScriptMotion *motion, ScriptVec *value);

int func_020247ec(ScriptBackground *background) {
    ScriptObjectStateView *object = &background->state;
    ScriptBackgroundData *data;
    int idx;
    int stop;
    u32 *initial;

    initial = object->pc;
    stop = 0;
    while (!stop && !func_02020324((ScriptObjectState *)object)) {
        u32 cmd = *object->pc;

        switch (cmd >> 24) {
        case 0x70:
            idx = ScriptObject_ReadOperand((ScriptObjectState *)object, (cmd >> 16) & 0xff, cmd & 0xffff);
            data = (ScriptBackgroundData *)object->pc[1];
            func_02024138(background, &data[idx]);
            object->pc += 2;
            break;
        case 0x71: {
            ScriptBackgroundData copy;

            idx = ScriptObject_ReadOperand((ScriptObjectState *)object, (cmd >> 16) & 0xff, cmd & 0xffff);
            data = (ScriptBackgroundData *)object->pc[1];
            copy = data[idx];
            copy.tileOffset += object->pc[2];
            copy.paletteOffset += object->pc[3];
            func_02024138(background, &copy);
            object->pc += 4;
            break;
        }
        case 0x72:
            func_020240d8(background);
            object->pc++;
            break;
        case 0x73:
            background->unkC8 = ScriptObject_ReadOperand((ScriptObjectState *)object, (cmd >> 16) & 0xff, cmd & 0xffff);
            object->pc++;
            break;
        case 0x74:
            background->visible = (u16)ScriptObject_ReadOperand((ScriptObjectState *)object, (cmd >> 16) & 0xff, cmd & 0xffff);
            func_02023ef4(background);
            object->pc++;
            break;
        case 0x75: {
            ScriptVec *pos = &background->pos;

            pos->x = (short)ScriptObject_ReadOperand((ScriptObjectState *)object, (cmd >> 16) & 0xff, object->pc[1] & 0xffff) << 4;
            pos->y = (short)ScriptObject_ReadOperand((ScriptObjectState *)object, (object->pc[0] >> 16) & 0xff, (object->pc[1] >> 16) & 0xffff) << 4;
            background->motion.from = *pos;
            object->pc += 3;
            break;
        }
        case 0x76:
            if (func_0201fbf8(object, &background->motion, &background->pos)) {
                stop = 1;
            }
            break;
        case 0x77:
            background->unkCA = ScriptObject_ReadOperand((ScriptObjectState *)object, (cmd >> 16) & 0xff, cmd & 0xffff);
            func_02023ddc(background);
            object->pc++;
            break;
        case 0x4e:
            switch ((cmd >> 16) & 15) {
            case 0:
                background->data.file = (char *)object->pc[1];
                object->pc += 2;
                break;
            case 1:
                idx = ScriptObject_ReadOperand((ScriptObjectState *)object, (cmd >> 20) & 15, cmd & 0xffff);
                background->data.file = ((char **)object->pc[1])[idx];
                object->pc += 2;
                break;
            case 2:
                idx = ScriptObject_ReadOperand((ScriptObjectState *)object, (cmd >> 20) & 15, cmd & 0xffff);
                background->data.file = (char *)func_020202a8(idx);
                object->pc++;
                break;
            }
            func_02024044(background);
            break;
        }
        if (object->pc != initial) {
            object->timer = 0;
        }
    }
    if (background->active && background->motion.active) {
        func_0201fa80(object, &background->motion, &background->pos);
    }
    object->timer++;
    return 1;
}
