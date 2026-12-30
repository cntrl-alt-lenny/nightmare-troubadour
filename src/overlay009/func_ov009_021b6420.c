extern char data_ov009_021b6954[];

extern int func_ov009_021b679c(void *state);
extern int ScriptPlayer_Update(void);
extern int func_ov009_021b6794(void *self); /* defined without parameters, but the caller passes the state */
extern int ScriptPlayer_Draw(void);

int func_ov009_021b6420(void) {
    int running = func_ov009_021b679c(data_ov009_021b6954);

    ScriptPlayer_Update();
    func_ov009_021b6794(data_ov009_021b6954);
    ScriptPlayer_Draw();
    return running == 0;
}
