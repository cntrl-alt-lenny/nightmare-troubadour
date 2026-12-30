#include "../game/script_objects.h"

extern int func_0201fa08(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value);
extern int func_02020134(ScriptObjectState *object);
extern int func_0201f890(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value);

/* The value of an operand, read as the current command says. */
#define OPERAND(half) \
    ScriptObject_ReadOperand(state, (*effect->state.pc >> 16) & 0xff, (half) & 0xffff)

int func_0202639c(ScriptEffect *effect) {
    ScriptObjectState *state = &effect->state;
    int stop = 0;
    u32 *start = state->pc;

    while (!stop && !func_02020134(&effect->state)) {
        switch (*effect->state.pc >> 24) {
        case 0x90:
            effect->mode = 1;
            if (func_0201fa08(&effect->state, &effect->brightnessMotion, &effect->brightness)) {
                stop = 1;
            }
            break;
        case 0x91:
            effect->window = OPERAND(*effect->state.pc);
            Script_EnableWindowEffect(effect);
            effect->state.pc++;
            break;
        case 0x92:
            Script_DisableWindowEffect(effect);
            effect->state.pc++;
            break;
        case 0x93: {
            ScriptVec *windowStart;
            ScriptVec *windowEnd;

            windowStart = &effect->windowStart;
            windowStart->x = (short)OPERAND(effect->state.pc[1]) << 4;
            windowStart->y = (short)OPERAND(effect->state.pc[1] >> 16) << 4;
            effect->windowStartMotion.from = *windowStart;
            windowEnd = &effect->windowEnd;
            windowEnd->x = (short)OPERAND(effect->state.pc[2]) << 4;
            windowEnd->y = (short)OPERAND(effect->state.pc[2] >> 16) << 4;
            effect->windowEndMotion.from = *windowEnd;
            effect->state.pc += 3;
            break;
        }
        case 0x94:
            if (func_0201fa08(&effect->state, &effect->windowStartMotion, &effect->windowStart)) {
                stop = 1;
            }
            break;
        case 0x95:
            if (func_0201fa08(&effect->state, &effect->windowEndMotion, &effect->windowEnd)) {
                stop = 1;
            }
            break;
        case 0x96:
            effect->windowInside = OPERAND(*effect->state.pc);
            Script_SetWindowMasks(effect);
            effect->state.pc++;
            break;
        case 0x97:
            effect->windowOutside = OPERAND(*effect->state.pc);
            Script_SetWindowMasks(effect);
            effect->state.pc++;
            break;
        case 0x98:
            effect->mode = 3;
            if (func_0201fa08(&effect->state, &effect->blendMotion, &effect->blend)) {
                stop = 1;
            }
            break;
        case 0x99: {
            int engine = OPERAND(*effect->state.pc);
            int first = OPERAND(effect->state.pc[1]);
            int second = OPERAND(effect->state.pc[1] >> 16);

            effect->engine = engine;
            effect->blendFirst = first;
            effect->blendSecond = second;
            effect->state.pc += 2;
            break;
        }
        case 0x9a:
            effect->blendType = OPERAND(*effect->state.pc);
            effect->state.pc++;
            break;
        }
        if (effect->state.pc != start) {
            effect->state.timer = 0;
        }
    }
    if (effect->active) {
        if (effect->brightnessMotion.active) {
            func_0201f890(&effect->state, &effect->brightnessMotion, &effect->brightness);
        }
        if (effect->windowStartMotion.active) {
            func_0201f890(&effect->state, &effect->windowStartMotion, &effect->windowStart);
        }
        if (effect->windowEndMotion.active) {
            func_0201f890(&effect->state, &effect->windowEndMotion, &effect->windowEnd);
        }
        if (effect->blendMotion.active) {
            func_0201f890(&effect->state, &effect->blendMotion, &effect->blend);
        }
    }
    effect->state.timer++;
    return 1;
}
