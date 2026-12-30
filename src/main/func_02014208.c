typedef struct {
    unsigned char pad0[0x3d0];
    unsigned int unk3d0_0 : 8;
    unsigned int unk3d0_8 : 16;
    unsigned int unk3d0_24 : 8;
    unsigned char pad3d4[0xb4];
    unsigned int unk488_0 : 1;
    unsigned int unk488_1 : 1;
    unsigned int unk488_2 : 30;
    unsigned char pad48c[8];
    unsigned int unk494_0 : 23;
    unsigned int unk494_23 : 1;
    unsigned int unk494_24 : 8;
    unsigned char pad498[0x14];
    int unk4ac;
    int unk4b0;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern void func_02017b08(void *arg0);
extern void func_020175d0(void *arg0);
extern void func_020170f4(void *arg0);
extern void func_02016cd4(void *arg0);
extern void func_02016b20(void *arg0);
extern void func_0201652c(void *arg0);
extern void func_02015aa4(void *arg0);
extern void func_02015290(void *arg0);
extern void func_02014bbc(void *arg0);
extern void func_02014774(void *arg0);
extern void func_02014364(void *arg0);

void func_02014208(void *arg0) {
    UnkStruct_02019a88 *work = func_02019a88();
    int prev = work->unk4ac;

    work->unk488_1 = 1;
    work->unk4ac = 10;
    while (work->unk488_1) {
        work->unk488_1 = 0;
        switch (work->unk4b0) {
        case 0:
            func_02017b08(arg0);
            break;
        case 1:
            func_020175d0(arg0);
            break;
        case 2:
            func_020170f4(arg0);
            break;
        case 3:
            func_02016cd4(arg0);
            break;
        case 4:
            func_02016b20(arg0);
            break;
        case 5:
            func_0201652c(arg0);
            break;
        case 6:
            func_02015aa4(arg0);
            break;
        case 7:
            func_02015290(arg0);
            break;
        case 8:
            func_02014bbc(arg0);
            break;
        case 9:
            func_02014774(arg0);
            break;
        case 10:
            func_02014364(arg0);
            break;
        }
    }
    if (work->unk4ac == 0 && work->unk3d0_8 != 0) {
        work->unk494_23 = 1;
    }
    if (work->unk4ac == 10) {
        work->unk4ac = prev;
    }
}
