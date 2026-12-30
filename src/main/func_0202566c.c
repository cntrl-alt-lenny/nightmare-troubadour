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

typedef struct {
    int unk0;
    int unk4;
    int x;
    int y;
    int unk10[4];
} ScriptSpriteDef;

typedef struct {
    int unk0[5];
    int x;
    int y;
    int unk1c[4];
} ScriptCellDef;

typedef struct {
    ScriptObjectState state;
    int unk68;
    char pad6c[0x13c];
    ScriptVec position;
    ScriptMotion motion;
    u16 unk1c4;
    u16 unk1c6;
    u16 unk1c8;
    u16 unk1ca_0 : 1;
    u16 unk1ca_1 : 1;
    u16 unk1ca_2 : 1;
} ScriptSprite;

extern int ScriptObject_ReadOperand(ScriptObjectState *object, int mode, int operand);
extern int func_0202542c(void *sprite, void *def);
extern int func_0202502c(void *sprite, void *def);
extern int func_020253c8(ScriptSprite *sprite);
extern int func_02024f4c(ScriptSprite *sprite);
extern int func_0201fbf8(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value);
extern int func_02024cbc(ScriptSprite *sprite, int paused, int playbackFlags, int index, int frame);
extern int func_02024c6c(ScriptSprite *sprite, int index, int on);
extern int func_020202a8(int index);
extern int func_02025240(void *sprite);
extern int func_02020324(ScriptObjectState *object);
extern int func_02024e74(ScriptSprite *sprite);
extern int func_0201fa80(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value);

/* The value of an operand, read as the current command says. */
#define OPERAND(half) \
    ScriptObject_ReadOperand(state, (*sprite->state.pc >> 16) & 0xff, (half) & 0xffff)
#define OPERAND4(half) \
    ScriptObject_ReadOperand(state, (*sprite->state.pc >> 20) & 0xf, (half) & 0xffff)
/* Commands 0x8a and 0x8b keep the mode of their second operand in the lower four bits. */
#define SECOND_OPERAND4(half) \
    ScriptObject_ReadOperand(state, (*sprite->state.pc >> 16) & 0xf, (half) & 0xffff)

int func_0202566c(ScriptSprite *sprite) {
    ScriptObjectState *state = &sprite->state;
    int stop = 0;
    u32 *start = state->pc;

    while (!stop && !func_02020324(&sprite->state)) {
        switch (*sprite->state.pc >> 24) {
        case 0x80: {
            int index = OPERAND(*sprite->state.pc);

            func_0202542c(sprite, &((ScriptSpriteDef *)sprite->state.pc[1])[index]);
            sprite->state.pc += 2;
            break;
        }
        case 0x81: {
            int index = OPERAND(*sprite->state.pc);
            ScriptSpriteDef def = ((ScriptSpriteDef *)sprite->state.pc[1])[index];

            def.x += sprite->state.pc[2];
            def.y += sprite->state.pc[3];
            func_0202542c(sprite, &def);
            sprite->state.pc += 4;
            break;
        }
        case 0x82: {
            int index = OPERAND(*sprite->state.pc);

            func_0202502c(sprite, &((ScriptCellDef *)sprite->state.pc[1])[index]);
            sprite->state.pc += 2;
            break;
        }
        case 0x83: {
            int index = OPERAND(*sprite->state.pc);
            ScriptCellDef def = ((ScriptCellDef *)sprite->state.pc[1])[index];

            def.x += sprite->state.pc[2];
            def.y += sprite->state.pc[3];
            func_0202502c(sprite, &def);
            sprite->state.pc += 4;
            break;
        }
        case 0x84:
            if (sprite->unk1ca_2) {
                func_020253c8(sprite);
            } else {
                func_02024f4c(sprite);
            }
            sprite->state.pc++;
            break;
        case 0x85:
            sprite->unk1c4 = OPERAND(*sprite->state.pc);
            sprite->state.pc++;
            break;
        case 0x86:
            sprite->unk1ca_1 = OPERAND(*sprite->state.pc);
            sprite->state.pc++;
            break;
        case 0x87: {
            ScriptVec *position = &sprite->position;
            ScriptMotion *motion = &sprite->motion;

            position->x = (short)OPERAND(sprite->state.pc[1]) << 4;
            position->y = (short)OPERAND(sprite->state.pc[1] >> 16) << 4;
            motion->from = *position;
            sprite->state.pc += 3;
            break;
        }
        case 0x88:
            if (func_0201fbf8(&sprite->state, &sprite->motion, &sprite->position)) {
                stop = 1;
            }
            break;
        case 0x89: {
            int first = OPERAND(sprite->state.pc[1]);
            int second = OPERAND(sprite->state.pc[1] >> 16);

            sprite->unk1c6 = first;
            sprite->unk1c8 = second;
            sprite->state.pc += 2;
            break;
        }
        case 0x8a: {
            short index = OPERAND4(sprite->state.pc[2]);
            int frame = SECOND_OPERAND4(sprite->state.pc[2] >> 16);

            func_02024cbc(sprite, sprite->state.pc[1] & 0xffff,
                (sprite->state.pc[1] >> 16) & 0xffff, index, frame);
            sprite->state.pc += 3;
            break;
        }
        case 0x8b: {
            short index = OPERAND4(*sprite->state.pc);
            int on = SECOND_OPERAND4(sprite->state.pc[1]);

            func_02024c6c(sprite, index, on);
            sprite->state.pc += 2;
            break;
        }
        case 0x4e:
            switch ((*sprite->state.pc >> 16) & 0xf) {
            case 0:
                sprite->unk68 = sprite->state.pc[1];
                sprite->state.pc += 2;
                break;
            case 1: {
                int index = OPERAND4(*sprite->state.pc);

                sprite->unk68 = ((int *)sprite->state.pc[1])[index];
                sprite->state.pc += 2;
                break;
            }
            case 2:
                sprite->unk68 = func_020202a8(OPERAND4(*sprite->state.pc));
                sprite->state.pc++;
                break;
            }
            func_02025240(sprite);
            break;
        }
        if (sprite->state.pc != start) {
            sprite->state.timer = 0;
        }
    }
    if (sprite->unk1ca_0 && !sprite->unk1ca_2) {
        func_02024e74(sprite);
    }
    if (sprite->unk1ca_0 && sprite->motion.active) {
        func_0201fa80(&sprite->state, &sprite->motion, &sprite->position);
    }
    sprite->state.timer++;
    return 1;
}
