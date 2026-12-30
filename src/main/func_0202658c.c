typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ScriptObjectState {
    u32 *pc;
    int timer;
    char pad8[0x60];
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

typedef struct ScriptEffect {
    ScriptObjectState state;
    ScriptVec brightness;
    ScriptVec windowStart;
    ScriptVec windowEnd;
    ScriptVec blend;
    ScriptMotion brightnessMotion;
    ScriptMotion windowStartMotion;
    ScriptMotion windowEndMotion;
    ScriptMotion blendMotion;
    int mode;
    short window;
    u16 windowInside;
    u16 windowOutside;
    short engine;
    short blendFirst;
    short blendSecond;
    short blendType;
    u16 active : 1;
} ScriptEffect;

extern int func_0201fbf8(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value);
extern int ScriptObject_ReadOperand(ScriptObjectState *object, int mode, int operand);
extern int Script_EnableWindowEffect(ScriptEffect *effect);
extern int Script_DisableWindowEffect(ScriptEffect *effect);
extern int Script_SetWindowMasks(ScriptEffect *effect);
extern int func_02020324(ScriptObjectState *object);
extern int func_0201fa80(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value);

/* The value of an operand, read as the current command says. */
#define OPERAND(half) \
    ScriptObject_ReadOperand(state, (*effect->state.pc >> 16) & 0xff, (half) & 0xffff)

int func_0202658c(ScriptEffect *effect) {
    ScriptObjectState *state = &effect->state;
    int stop = 0;
    u32 *start = state->pc;

    while (!stop && !func_02020324(&effect->state)) {
        switch (*effect->state.pc >> 24) {
        case 0x90:
            effect->mode = 1;
            if (func_0201fbf8(&effect->state, &effect->brightnessMotion, &effect->brightness)) {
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
            if (func_0201fbf8(&effect->state, &effect->windowStartMotion, &effect->windowStart)) {
                stop = 1;
            }
            break;
        case 0x95:
            if (func_0201fbf8(&effect->state, &effect->windowEndMotion, &effect->windowEnd)) {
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
            if (func_0201fbf8(&effect->state, &effect->blendMotion, &effect->blend)) {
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
            func_0201fa80(&effect->state, &effect->brightnessMotion, &effect->brightness);
        }
        if (effect->windowStartMotion.active) {
            func_0201fa80(&effect->state, &effect->windowStartMotion, &effect->windowStart);
        }
        if (effect->windowEndMotion.active) {
            func_0201fa80(&effect->state, &effect->windowEndMotion, &effect->windowEnd);
        }
        if (effect->blendMotion.active) {
            func_0201fa80(&effect->state, &effect->blendMotion, &effect->blend);
        }
    }
    effect->state.timer++;
    return 1;
}
