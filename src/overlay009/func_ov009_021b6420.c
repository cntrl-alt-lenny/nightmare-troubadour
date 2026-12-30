typedef struct Script Script;

typedef struct {
    Script *script;
    int state;
    int timer;
    int unkC;
    int unk10;
} ScriptHolder;

extern ScriptHolder data_ov009_021b6954;

extern int func_ov009_021b679c(ScriptHolder *holder);
extern int ScriptPlayer_Update(void);
extern int func_ov009_021b6794(void *self);
extern int ScriptPlayer_Draw(void);

int func_ov009_021b6420(void) {
    int running = func_ov009_021b679c(&data_ov009_021b6954);

    ScriptPlayer_Update();
    func_ov009_021b6794(&data_ov009_021b6954);
    ScriptPlayer_Draw();
    return running == 0;
}
