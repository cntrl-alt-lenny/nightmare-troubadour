typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x48c];
    u32 unk48C;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

int func_020199d4(void) {
    return func_02019a88()->unk48C != 0;
}
