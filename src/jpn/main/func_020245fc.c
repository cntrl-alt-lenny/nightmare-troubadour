#include "../game/script_player.h"
#include "../game/script_objects.h"

extern int func_02023f48(ScriptBackground *background, ScriptBackgroundData *data);
extern int func_02023ee8(ScriptBackground *background);
extern int func_02023d04(ScriptBackground *background);
extern int func_0201fa08(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value);
extern int func_02023bec(ScriptBackground *background);
extern int func_02023e54(ScriptBackground *background);
extern int func_02020134(ScriptObjectState *object);
extern int func_0201f890(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value);

int func_020245fc(ScriptBackground *background) {
    ScriptObjectState *object = &background->state;
    ScriptBackgroundData *data;
    int idx;
    int stop;
    u32 *initial;

    initial = object->pc;
    stop = 0;
    while (!stop && !func_02020134(object)) {
        u32 cmd = *object->pc;

        switch (cmd >> 24) {
        case 0x70:
            idx = ScriptObject_ReadOperand(object, (cmd >> 16) & 0xff, cmd & 0xffff);
            data = (ScriptBackgroundData *)object->pc[1];
            func_02023f48(background, &data[idx]);
            object->pc += 2;
            break;
        case 0x71: {
            ScriptBackgroundData copy;

            idx = ScriptObject_ReadOperand(object, (cmd >> 16) & 0xff, cmd & 0xffff);
            data = (ScriptBackgroundData *)object->pc[1];
            copy = data[idx];
            copy.tileOffset += object->pc[2];
            copy.paletteOffset += object->pc[3];
            func_02023f48(background, &copy);
            object->pc += 4;
            break;
        }
        case 0x72:
            func_02023ee8(background);
            object->pc++;
            break;
        case 0x73:
            background->layer = ScriptObject_ReadOperand(object, (cmd >> 16) & 0xff, cmd & 0xffff);
            object->pc++;
            break;
        case 0x74:
            background->visible = (u16)ScriptObject_ReadOperand(object, (cmd >> 16) & 0xff, cmd & 0xffff);
            func_02023d04(background);
            object->pc++;
            break;
        case 0x75: {
            ScriptVec *pos = &background->pos;

            pos->x = (short)ScriptObject_ReadOperand(object, (cmd >> 16) & 0xff, object->pc[1] & 0xffff) << 4;
            pos->y = (short)ScriptObject_ReadOperand(object, (object->pc[0] >> 16) & 0xff, (object->pc[1] >> 16) & 0xffff) << 4;
            background->motion.from = *pos;
            object->pc += 3;
            break;
        }
        case 0x76:
            if (func_0201fa08(object, &background->motion, &background->pos)) {
                stop = 1;
            }
            break;
        case 0x77:
            background->priority = ScriptObject_ReadOperand(object, (cmd >> 16) & 0xff, cmd & 0xffff);
            func_02023bec(background);
            object->pc++;
            break;
        case 0x4e:
            switch ((cmd >> 16) & 15) {
            case 0:
                background->data.file = (char *)object->pc[1];
                object->pc += 2;
                break;
            case 1:
                idx = ScriptObject_ReadOperand(object, (cmd >> 20) & 15, cmd & 0xffff);
                background->data.file = ((char **)object->pc[1])[idx];
                object->pc += 2;
                break;
            case 2:
                idx = ScriptObject_ReadOperand(object, (cmd >> 20) & 15, cmd & 0xffff);
                background->data.file = func_020200b8(idx);
                object->pc++;
                break;
            }
            func_02023e54(background);
            break;
        }
        if (object->pc != initial) {
            object->timer = 0;
        }
    }
    if (background->active && background->motion.active) {
        func_0201f890(object, &background->motion, &background->pos);
    }
    object->timer++;
    return 1;
}
