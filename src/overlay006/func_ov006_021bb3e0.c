extern char data_ov006_021c0370[];
extern char data_ov006_021c03f4[];

extern int func_ov006_021be41c(void *state);
extern int func_ov006_021bee04(void *state);
extern int ScriptPlayer_Update(void);
extern int func_ov006_021be414(void *self); /* defined without parameters, but the caller passes the state */
extern int func_ov006_021bedfc(void *self); /* the same */
extern int ScriptPlayer_Draw(void);

int func_ov006_021bb3e0(void) {
    int running = func_ov006_021be41c(data_ov006_021c0370);

    func_ov006_021bee04(data_ov006_021c03f4);
    ScriptPlayer_Update();
    func_ov006_021be414(data_ov006_021c0370);
    func_ov006_021bedfc(data_ov006_021c03f4);
    ScriptPlayer_Draw();
    return running == 0;
}
