typedef unsigned char u8;

typedef struct {
    char pad0[0x14];
    u8 unk14[4];
} UnkStruct_02019a88_0;

typedef struct {
    UnkStruct_02019a88_0 unk0[1]; /* real count not known */
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_02018a60(int a, int b, int c) {
    UnkStruct_02019a88 *work = func_02019a88();
    u8 *p = work->unk0[a - 1].unk14;
    int total = p[b] + c;

    if (total > 0xff) {
        p[b] = 0xff;
    } else if (total < 0) {
        p[b] = 0;
    } else {
        p[b] = total;
    }
}
