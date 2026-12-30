typedef struct Script Script;

typedef struct {
    Script *script;
    int state;
    int timer;
    int unkC;
} ScriptHolder;

extern int Script_GetSharedValue(int index);
extern int func_ov009_021b675c(ScriptHolder *holder);
extern int func_0201edf0(Script *script);
extern int func_ov009_021b66ac(ScriptHolder *holder);

int func_ov009_021b679c(ScriptHolder *holder) {
    Script_GetSharedValue(0);
    switch (holder->state) {
    case 0:
        if (holder->timer == 3) {
            func_ov009_021b675c(holder);
            holder->unkC = 0x96;
            holder->state = 1;
            holder->timer = 0;
        }
        break;
    case 1:
        if (func_0201edf0(holder->script) == 0) {
            holder->script = 0;
            holder->state = 2;
            holder->timer = 0;
        } else {
            func_ov009_021b66ac(holder);
        }
        break;
    case 2:
        return 0;
    }
    holder->timer++;
    return 1;
}
