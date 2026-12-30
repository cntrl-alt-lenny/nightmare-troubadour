typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    short x, y, z;
} ScriptLightDirection;

typedef struct {
    ScriptLightDirection direction;
    u16 colour;
} ScriptLight;

typedef struct {
    u32 *pc;
    int timer;
} ScriptObjectState;

typedef struct {
    ScriptObjectState state;
    char pad8[0x60];
    ScriptLight lights[4];
} ScriptLightSet;

extern int func_02020324(ScriptObjectState *object);
extern int Script_ResetLights(ScriptLightSet *o);
extern int ScriptObject_ReadOperand(ScriptObjectState *object, int mode, int operand);
extern void VEC_Fx16Normalize(short *v, short *out);

int func_02021850(ScriptLightSet *o) {
    u32 *start = o->state.pc;
    ScriptLightDirection v;
    int index, red, green, blue;

    while (func_02020324(&o->state) == 0) {
        switch (*o->state.pc >> 24) {
        case 0x30:
            Script_ResetLights(o);
            o->state.pc++;
            break;
        case 0x31:
            index = ScriptObject_ReadOperand(&o->state, (*o->state.pc >> 20) & 15, *o->state.pc & 0xffff);
            v.x = ScriptObject_ReadOperand(&o->state, (*o->state.pc >> 16) & 15, o->state.pc[1] & 0xffff);
            v.y = ScriptObject_ReadOperand(&o->state, (*o->state.pc >> 16) & 15, (o->state.pc[1] >> 16) & 0xffff);
            v.z = ScriptObject_ReadOperand(&o->state, (*o->state.pc >> 16) & 15, o->state.pc[2] & 0xffff);
            VEC_Fx16Normalize(&v.x, &v.x);
            o->lights[index].direction = v;
            o->state.pc += 3;
            break;
        case 0x32:
            index = ScriptObject_ReadOperand(&o->state, (*o->state.pc >> 20) & 15, *o->state.pc & 0xffff);
            red = ScriptObject_ReadOperand(&o->state, (*o->state.pc >> 16) & 15, o->state.pc[1] & 0xffff);
            green = ScriptObject_ReadOperand(&o->state, (*o->state.pc >> 16) & 15, (o->state.pc[1] >> 16) & 0xffff);
            blue = ScriptObject_ReadOperand(&o->state, (*o->state.pc >> 16) & 15, o->state.pc[2] & 0xffff);
            o->lights[index].colour = red | (green << 5) | (blue << 10);
            o->state.pc += 3;
            break;
        }
        if (o->state.pc != start) {
            o->state.timer = 0;
        }
    }
    o->state.timer++;
    return 1;
}
