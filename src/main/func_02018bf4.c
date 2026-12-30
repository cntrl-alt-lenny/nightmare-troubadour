typedef unsigned short u16;

typedef struct {
    char pad0[0x480];
    u16 unk480;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

int func_02018bf4(void) {
    return func_02019a88()->unk480;
}
