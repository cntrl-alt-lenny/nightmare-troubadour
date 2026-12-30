typedef struct {
    char pad0[0xb64];
    int unkb64;
    int unkb68;
} Struct_02094160;

extern Struct_02094160 gSharedState;
extern void func_0202d7fc(int a, int b, int c, int d);

int func_ov000_021c24e0(int *args) {
    int value = args[1];

    gSharedState.unkb68 = gSharedState.unkb64;
    gSharedState.unkb64 = value;
    func_0202d7fc(value, 1, 0, -1);
    return 1;
}
