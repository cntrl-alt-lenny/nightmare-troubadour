typedef unsigned int u32;

typedef struct {
    char pad0[0x494];
    u32 pad494_0 : 3;
    u32 unk494_3 : 1;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

u32 func_02019968(void) {
    return func_02019a88()->unk494_3;
}
