typedef struct {
    char pad0[0x18];
    int unk18_0 : 7;
    int unk18_7 : 5;
    int unk18_12 : 20;
} Struct_020192dc;

extern Struct_020192dc *func_020192dc(void);

int func_02009f3c(void) {
    return func_020192dc()->unk18_7 >= 10;
}
