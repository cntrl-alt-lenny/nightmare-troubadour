typedef struct {
    char pad0[0x494];
    unsigned int unk494_0 : 20;
    unsigned int unk494_20 : 2;
    unsigned int unk494_22 : 10;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

int func_02018200(void) {
    switch (func_02019a88()->unk494_20) {
    case 0:
        return 0x14;
    case 1:
        return 0x64;
    case 2:
        return 0;
    }
    return 0x14;
}
