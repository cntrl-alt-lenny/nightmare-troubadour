typedef unsigned int u32;

typedef struct {
    int unk0;
    int unk4;
    u32 unk8_0 : 4;
    u32 unk8_4 : 28;
    int unkc;
    u32 unk10_0 : 8;
    u32 unk10_8 : 16;
    u32 unk10_24 : 8;
} UnkStruct_020180a8;

typedef struct {
    unsigned char pad0[0x480];
    u32 unk480_0 : 24;
    u32 unk480_24 : 1;
    u32 unk480_25 : 7;
    unsigned char pad484[4];
    u32 unk488_0 : 1;
    u32 unk488_1 : 31;
    unsigned char pad48c[4];
    u32 unk490;
    u32 unk494_0 : 1;
    u32 unk494_1 : 6;
    u32 unk494_7 : 1;
    u32 unk494_8 : 24;
    unsigned char pad498[0x1c];
    int unk4b4;
    int unk4b8;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern unsigned int func_020180a8(UnkStruct_020180a8 *arg0);
extern void func_02019840(int a, u32 b);
extern void func_02018080(int arg0, int arg1);
extern void func_0201805c(void);
extern int func_02018a04(int id, int result);
extern unsigned int func_02018b18(void);
extern void func_02018c14(int arg0);
extern int func_020189a8(void);
extern int func_02013010(void);
extern void func_020180c8(void);

void func_02017b08(UnkStruct_020180a8 *arg0) {
    UnkStruct_02019a88 *work = func_02019a88();

    if (work->unk4b4 == 0) {
        arg0->unk10_8 = 1;
        return;
    }
    if (work->unk4b4 == 1 && work->unk480_24) {
        arg0->unk10_8 = 2;
        work->unk494_7 = 0;
        return;
    }
    if (work->unk4b4 == 2 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_020180a8(arg0) == 4) {
            arg0->unk10_8 = 3;
            return;
        }
        arg0->unk10_8 = 0x75;
        return;
    }
    if (work->unk4b4 == 3 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 8;
        }
        if (work->unk4b8 == 8 && func_020180a8(arg0) == 9) {
            arg0->unk10_8 = 0x65;
            return;
        }
        if (work->unk4b8 == 7) {
            arg0->unk10_8 = 4;
            return;
        }
        if (work->unk4b8 == 6) {
            arg0->unk10_8 = 5;
            return;
        }
        if (work->unk4b8 == 5) {
            arg0->unk10_8 = 6;
            return;
        }
        if (work->unk4b8 == 4) {
            arg0->unk10_8 = 7;
            return;
        }
        if (work->unk4b8 == 3) {
            arg0->unk10_8 = 8;
            return;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 9;
            return;
        }
        if (work->unk4b8 == 1 && func_020180a8(arg0) == 3) {
            arg0->unk10_8 = 0x75;
            work->unk490 |= 1;
        }
        return;
    }
    if (work->unk4b4 == 4 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 4;
        }
        if (work->unk4b8 == 4 && func_020180a8(arg0) == 9) {
            arg0->unk10_8 = 0x69;
            func_02019840(1, 1);
            func_02019840(2, 1);
            return;
        }
        if (work->unk4b8 == 3) {
            arg0->unk10_8 = 10;
            return;
        }
        if (work->unk4b8 == 2) {
            work->unk490 &= ~1;
            func_02018080(4, 1);
            func_0201805c();
            return;
        }
        if (work->unk4b8 == 1 && func_02018a04(2, 0) >= 1 && func_02018a04(4, 0) >= 1 &&
            func_02018a04(0x13, 0) >= 1 && func_02018a04(0x19, 0) >= 1 &&
            func_02018a04(0x28, 0) >= 1 && (int)func_02018b18() >= 4) {
            func_02018c14(1);
        }
        return;
    }
    if (work->unk4b4 == 5 && work->unk480_24 && func_020189a8() == 1) {
        arg0->unk10_8 = 11;
        work->unk490 &= ~1;
        return;
    }
    if (work->unk4b4 == 6 && work->unk480_24 && func_020180a8(arg0) == 4 && func_02013010() == 0) {
        arg0->unk10_8 = 12;
        func_020180c8();
        work->unk494_0 = 1;
        if (!work->unk488_0) {
            func_02019840(3, 1);
        }
    }
}
