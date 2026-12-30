typedef struct Script Script;

typedef struct {
    Script *script;
    int state;
    int timer;
} ScriptHolder;

extern int func_ov003_021b9674(ScriptHolder *holder);
extern int func_ov003_021b92a8(ScriptHolder *holder);

int func_ov003_021b96fc(ScriptHolder *holder) {
    switch (holder->state) {
    case 0:
        if (holder->timer == 3) {
            func_ov003_021b9674(holder);
            holder->state = 1;
            holder->timer = 0;
        }
        break;
    case 1:
        func_ov003_021b92a8(holder);
        break;
    case 2:
        return 0;
    }
    holder->timer++;
    return 1;
}
