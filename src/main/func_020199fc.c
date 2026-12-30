typedef unsigned short u16;

typedef struct {
    char pad0[0xc];
    u16 unkc;
    char pade[0xa];
} UnkEntry_02019a88;

typedef struct {
    UnkEntry_02019a88 unk0[41];
    char pad3d8[0xb4];
    int unk48c;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

int func_020199fc(int a) {
    UnkStruct_02019a88 *state = func_02019a88();
    int flags = state->unk48c;

    if (flags & (1u << (a - 1))) {
        return 1;
    }
    return 0;
}
