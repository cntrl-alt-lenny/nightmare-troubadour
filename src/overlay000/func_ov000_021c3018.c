typedef struct {
    unsigned char pad0[0x10];
    unsigned int unk10_0 : 24;
    unsigned int unk10_24 : 6;
    unsigned int unk10_30 : 2;
    unsigned char pad14[4];
    unsigned int unk18_0 : 2;
    unsigned int unk18_2 : 5;
    unsigned int unk18_7 : 5;
    unsigned int unk18_12 : 20;
} Struct_020192dc;

extern Struct_020192dc *func_020192dc(void);

int func_ov000_021c3018(int *args) {
    func_020192dc()->unk18_2 = args[1];
    func_020192dc()->unk18_7 = args[2];
    return 1;
}
