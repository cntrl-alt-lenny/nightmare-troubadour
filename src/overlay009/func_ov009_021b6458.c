typedef struct {
    char pad0[0x10];
    int unk10;
} Struct_021b6954;

typedef struct {
    char pad0[0x30];
    int unk30;
    int unk34;
} SharedState;

extern Struct_021b6954 data_ov009_021b6954;
extern SharedState gSharedState;

extern int func_ov009_021b6854(void *handle);
extern void func_0201f2cc(void);
extern void func_020074b8(void);

int func_ov009_021b6458(void) {
    gSharedState.unk30 = data_ov009_021b6954.unk10 == 0;
    gSharedState.unk34 = 0;
    func_ov009_021b6854(&data_ov009_021b6954);
    func_0201f2cc();
    func_020074b8();
    return 1;
}
