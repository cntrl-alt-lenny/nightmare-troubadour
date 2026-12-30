typedef struct Script Script;

typedef struct {
    Script *script;
    int state;
    int timer;
} ScriptHolder;

extern int Script_GetSharedValue(int index);
extern int func_ov010_021bea8c(ScriptHolder *holder);
extern void func_ov010_021be908(ScriptHolder *holder);
extern int func_0201edf0(Script *script);

int func_ov010_021beb34(ScriptHolder *holder) {
    Script_GetSharedValue(0);
    switch (holder->state) {
    case 0:
        if (holder->timer == 3) {
            func_ov010_021bea8c(holder);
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
            func_ov010_021be908(holder);
        }
        break;
    case 2:
        return 0;
    }
    holder->timer++;
    return 1;
}
