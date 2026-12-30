typedef unsigned int u32;

typedef struct {
    char pad0[0x494];
    u32 unk494_0 : 14;
    u32 unk494_14 : 2;
    u32 unk494_16 : 16;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

u32 func_020188ec(void) {
    return func_02019a88()->unk494_14;
}
