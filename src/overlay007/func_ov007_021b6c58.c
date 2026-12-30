typedef struct Script Script;

typedef struct {
    Script *script;
    int state;
    int timer;
} ScriptHolder;

extern int func_ov007_021b6ba8(ScriptHolder *holder);
extern int func_ov007_021b6994(ScriptHolder *holder);
extern int Script_IsOpen(Script *script);

int func_ov007_021b6c58(ScriptHolder *holder) {
    switch (holder->state) {
    case 0:
        if (holder->timer == 3) {
            func_ov007_021b6ba8(holder);
            holder->state = 1;
            holder->timer = 0;
        }
        break;
    case 1:
        func_ov007_021b6994(holder);
        if (Script_IsOpen(holder->script) == 0) {
            holder->script = 0;
            holder->state = 2;
            holder->timer = 0;
        }
        break;
    case 2:
        return 0;
    }
    holder->timer++;
    return 1;
}
