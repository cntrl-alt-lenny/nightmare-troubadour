typedef struct {
    void *script;
    int state;
    int timer;
} ScriptHolder;

extern ScriptHolder data_ov003_021bb3a8;
extern int func_ov003_021b9774(void **script);
extern int func_0201f2cc(void);
extern void func_02005be4(void);
extern void func_020074b8(void);

int func_ov003_021b9050(void) {
    func_ov003_021b9774(&data_ov003_021bb3a8.script);
    func_0201f2cc();
    func_02005be4();
    func_020074b8();
    return 1;
}
