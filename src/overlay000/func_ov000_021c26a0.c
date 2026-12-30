typedef unsigned int u32;

typedef struct {
    char pad0[0x494];
    u32 unk494_0 : 22;
    u32 unk494_22 : 1;
    u32 unk494_23 : 9;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern int func_ov000_021c26d8(void);

int func_ov000_021c26a0(void) {
    if (!func_02019a88()->unk494_22) {
        return 0;
    }
    return func_ov000_021c26d8();
}
