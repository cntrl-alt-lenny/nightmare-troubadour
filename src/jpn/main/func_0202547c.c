#include "../game/script_player.h"
#include "../game/script_objects.h"

extern int func_0202523c(ScriptSprite *sprite, ScriptSpriteData *def);
extern int func_02024e3c(ScriptSprite *sprite, ScriptAnimationData *def);
extern int func_020251d8(ScriptSprite *sprite);
extern int func_02024d5c(ScriptSprite *sprite);
extern int func_0201fa08(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value);
extern int func_02024acc(ScriptSprite *sprite, int paused, int playbackFlags, int index, int frame);
extern int func_02024a7c(ScriptSprite *sprite, int index, int on);
extern int func_02025050(ScriptSprite *sprite);
extern int func_02020134(ScriptObjectState *object);
extern int func_02024c84(ScriptSprite *sprite);
extern int func_0201f890(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value);

/* The value of an operand, read as the current command says. */
#define OPERAND(half) \
    ScriptObject_ReadOperand(state, (*sprite->state.pc >> 16) & 0xff, (half) & 0xffff)
#define OPERAND4(half) \
    ScriptObject_ReadOperand(state, (*sprite->state.pc >> 20) & 0xf, (half) & 0xffff)
/* Commands 0x8a and 0x8b keep the mode of their second operand in the lower four bits. */
#define SECOND_OPERAND4(half) \
    ScriptObject_ReadOperand(state, (*sprite->state.pc >> 16) & 0xf, (half) & 0xffff)

int func_0202547c(ScriptSprite *sprite) {
    ScriptObjectState *state = &sprite->state;
    int stop = 0;
    u32 *start = state->pc;

    while (!stop && !func_02020134(&sprite->state)) {
        switch (*sprite->state.pc >> 24) {
        case 0x80: {
            int index = OPERAND(*sprite->state.pc);

            func_0202523c(sprite, &((ScriptSpriteData *)sprite->state.pc[1])[index]);
            sprite->state.pc += 2;
            break;
        }
        case 0x81: {
            int index = OPERAND(*sprite->state.pc);
            ScriptSpriteData def = ((ScriptSpriteData *)sprite->state.pc[1])[index];

            def.pictureOffset += sprite->state.pc[2];
            def.paletteOffset += sprite->state.pc[3];
            func_0202523c(sprite, &def);
            sprite->state.pc += 4;
            break;
        }
        case 0x82: {
            int index = OPERAND(*sprite->state.pc);

            func_02024e3c(sprite, &((ScriptAnimationData *)sprite->state.pc[1])[index]);
            sprite->state.pc += 2;
            break;
        }
        case 0x83: {
            int index = OPERAND(*sprite->state.pc);
            ScriptAnimationData def = ((ScriptAnimationData *)sprite->state.pc[1])[index];

            def.pictureOffset += sprite->state.pc[2];
            def.paletteOffset += sprite->state.pc[3];
            func_02024e3c(sprite, &def);
            sprite->state.pc += 4;
            break;
        }
        case 0x84:
            if (sprite->isStill) {
                func_020251d8(sprite);
            } else {
                func_02024d5c(sprite);
            }
            sprite->state.pc++;
            break;
        case 0x85:
            sprite->screen = OPERAND(*sprite->state.pc);
            sprite->state.pc++;
            break;
        case 0x86:
            sprite->visible = OPERAND(*sprite->state.pc);
            sprite->state.pc++;
            break;
        case 0x87: {
            ScriptVec *position = &sprite->pos;
            ScriptMotion *motion = &sprite->motion;

            position->x = (short)OPERAND(sprite->state.pc[1]) * 16;
            position->y = (short)OPERAND(sprite->state.pc[1] >> 16) * 16;
            motion->from = *position;
            sprite->state.pc += 3;
            break;
        }
        case 0x88:
            if (func_0201fa08(&sprite->state, &sprite->motion, &sprite->pos)) {
                stop = 1;
            }
            break;
        case 0x89: {
            int first = OPERAND(sprite->state.pc[1]);
            int second = OPERAND(sprite->state.pc[1] >> 16);

            sprite->priority = first;
            sprite->order = second;
            sprite->state.pc += 2;
            break;
        }
        case 0x8a: {
            short index = OPERAND4(sprite->state.pc[2]);
            int frame = SECOND_OPERAND4(sprite->state.pc[2] >> 16);

            func_02024acc(sprite, sprite->state.pc[1] & 0xffff,
                (sprite->state.pc[1] >> 16) & 0xffff, index, frame);
            sprite->state.pc += 3;
            break;
        }
        case 0x8b: {
            short index = OPERAND4(*sprite->state.pc);
            int on = SECOND_OPERAND4(sprite->state.pc[1]);

            func_02024a7c(sprite, index, on);
            sprite->state.pc += 2;
            break;
        }
        case 0x4e:
            switch ((*sprite->state.pc >> 16) & 0xf) {
            case 0:
                sprite->still.data.file = (const char *)sprite->state.pc[1];
                sprite->state.pc += 2;
                break;
            case 1: {
                int index = OPERAND4(*sprite->state.pc);

                sprite->still.data.file = ((const char **)sprite->state.pc[1])[index];
                sprite->state.pc += 2;
                break;
            }
            case 2:
                sprite->still.data.file = func_020200b8(OPERAND4(*sprite->state.pc));
                sprite->state.pc++;
                break;
            }
            func_02025050(sprite);
            break;
        }
        if (sprite->state.pc != start) {
            sprite->state.timer = 0;
        }
    }
    if (sprite->active && !sprite->isStill) {
        func_02024c84(sprite);
    }
    if (sprite->active && sprite->motion.active) {
        func_0201f890(&sprite->state, &sprite->motion, &sprite->pos);
    }
    sprite->state.timer++;
    return 1;
}
