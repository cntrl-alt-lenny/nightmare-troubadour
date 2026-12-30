typedef struct {
    int unk0;
    char pad4[0x18];
} UnkStruct_020138e4;

typedef struct {
    char pad0[0x3c0];
    UnkStruct_020138e4 unk3c0;
    char pad3dc[0x4b0 - 0x3dc];
    unsigned int unk4b0;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern int rand(void);
extern int func_ov000_021c3fa8(int arg0, int arg1);

void func_02013570(void) {
    UnkStruct_02019a88 *work = func_02019a88();
    UnkStruct_020138e4 *event = &work->unk3c0;
    int row = 0;

    switch (work->unk4b0) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 10:
        row = 2;
        break;
    case 6:
        row = 4;
        break;
    case 5:
    case 7:
        row = 3;
        break;
    case 8:
    case 9:
        row = 5;
        break;
    }
    event->unk0 = func_ov000_021c3fa8(row, rand() * 10 / 32768 + 1);
}
