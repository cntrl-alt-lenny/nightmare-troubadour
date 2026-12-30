typedef struct {
    char pad0[0x480];
    unsigned short unk480;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_02018bc0(int count) {
    UnkStruct_02019a88 *work = func_02019a88();
    int sum = work->unk480 + count;

    if (sum > 0xffff) {
        work->unk480 = 0xffff;
    } else {
        work->unk480 = sum;
    }
}
