typedef struct {
    unsigned char pad0[0x480];
    unsigned int unk480;
    unsigned char pad484[0x2c];
    int unk4b0;
    unsigned int unk4b4;
    unsigned int unk4b8;
    int unk4bc;
} UnkStruct_02019a88;

extern unsigned char data_02060b4c[];
extern UnkStruct_02019a88 *func_02019a88(void);
extern void func_02018c9c(int count);

void func_02018c14(int arg0) {
    UnkStruct_02019a88 *work = func_02019a88();
    unsigned int limit = data_02060b4c[work->unk4b0];

    if (work->unk4b8 > 1) {
        work->unk4b8--;
    } else {
        work->unk4b8 = 0;
        if (work->unk4bc == 0) {
            if (work->unk4b4 + arg0 < limit) {
                work->unk4b4 += arg0;
            } else {
                func_02018c9c(1);
                work->unk4b4 = 0;
            }
        }
    }
    work->unk480 |= 0x1000000;
}
