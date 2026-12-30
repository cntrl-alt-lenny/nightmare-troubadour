typedef struct {
    unsigned char pad0[0x10];
    unsigned int unk10_0 : 24;
    unsigned int unk10_24 : 6;
    unsigned int unk10_30 : 2;
} Struct_020192dc;

extern Struct_020192dc *func_020192dc(void);
extern void func_0201874c(int arg0);

int func_ov000_021c3114(void) {
    func_0201874c(func_020192dc()->unk10_24);
    return 1;
}
