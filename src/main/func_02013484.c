typedef struct {
    int unk0;
    char pad4[0x18];
} UnkStruct_020138e4;

typedef struct {
    char pad0[0x3c0];
    UnkStruct_020138e4 unk3c0;
    char pad3dc[0x482 - 0x3dc];
    char unk482;
    char pad483[0x494 - 0x483];
    unsigned int unk494_0 : 18;
    unsigned int unk494_18 : 1;
    unsigned int unk494_19 : 13;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern int func_ov000_021c3fa8(int arg0, int arg1);

void func_02013484(void) {
    UnkStruct_02019a88 *work = func_02019a88();
    UnkStruct_020138e4 *event = &work->unk3c0;

    switch (work->unk482) {
    case '4':
        event->unk0 = func_ov000_021c3fa8(1, 1);
        return;
    case '3':
        event->unk0 = func_ov000_021c3fa8(1, 3);
        return;
    case '2':
        if (work->unk494_18) {
            event->unk0 = func_ov000_021c3fa8(1, 6);
        } else {
            event->unk0 = func_ov000_021c3fa8(1, 2);
        }
        return;
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
    case ':':
        event->unk0 = func_ov000_021c3fa8(1, 6);
        return;
    case '1':
        event->unk0 = func_ov000_021c3fa8(1, 6);
        return;
    }
}
