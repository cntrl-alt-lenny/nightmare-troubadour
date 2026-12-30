typedef struct {
    unsigned char pad0[0x494];
    unsigned int unk494_0 : 8;
    unsigned int unk494_8 : 1;
    unsigned int unk494_9 : 23;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern int func_02018ce0(void);
extern unsigned int func_02018b28(int index);

int func_020192f8(void) {
    int result = 0;

    switch (func_02018ce0()) {
    case 0:
    case 1:
        break;
    case 2:
        if (func_02019a88()->unk494_8 == 0) {
            result = 7;
        }
        break;
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        if (func_02018b28(0) == 2 && func_02019a88()->unk494_8 == 0) {
            result = 9;
        }
        break;
    case 7:
        result = 8;
        break;
    case 9:
        result = 10;
        break;
    case 8:
    case 10:
        break;
    }
    return result;
}
