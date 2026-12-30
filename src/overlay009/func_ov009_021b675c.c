typedef struct Script Script;

typedef struct {
    Script *script;
} ScriptHolder;

extern char data_0206a000[];

extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);

int func_ov009_021b675c(ScriptHolder *holder) {
    if (holder->script == 0) {
        holder->script = func_0201f130(data_0206a000);
        Script_Start(holder->script);
    }
    return 1;
}
