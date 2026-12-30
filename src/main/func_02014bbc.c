typedef unsigned int u32;

typedef struct {
    unsigned char pad0[0x480];
    unsigned int unk480_0 : 16;
    unsigned int unk480_16 : 8;
    unsigned int unk480_24 : 1;
    unsigned int unk480_25 : 7;
    unsigned int unk484;
    unsigned int unk488_0 : 1;
    unsigned int unk488_1 : 31;
    unsigned char pad48c[0x8];
    unsigned int unk494_0 : 1;
    unsigned int unk494_1 : 1;
    unsigned int unk494_2 : 10;
    unsigned int unk494_12 : 1;
    unsigned int unk494_13 : 1;
    unsigned int unk494_14 : 2;
    unsigned int unk494_16 : 1;
    unsigned int unk494_17 : 15;
    unsigned char pad498[0x14];
    int unk4ac;
    unsigned char pad4b0[0x4];
    int unk4b4;
    int unk4b8;
} UnkStruct_02019a88;

typedef struct {
    unsigned char pad0[0x4];
    int unk4;
    unsigned char pad8[0x8];
    unsigned int unk10_0 : 8;
    unsigned int unk10_8 : 16;
    unsigned int unk10_24 : 8;
} UnkStruct_020180a8;

extern UnkStruct_02019a88 *func_02019a88(void);
extern unsigned int func_020180a8(UnkStruct_020180a8 *arg0);
extern void func_020180c8(void);
extern void func_02019840(int a, u32 b);
extern int func_020189a8(void);
extern unsigned int func_020189e0(void);
extern void func_020189c8(int a);

void func_02014bbc(UnkStruct_020180a8 *arg0) {
    UnkStruct_02019a88 *work = func_02019a88();

    if (work->unk4b4 == 0 && work->unk480_24 && func_020180a8(arg0) == 4 && work->unk484 < work->unk480_0) {
        arg0->unk10_8 = 1;
        func_020180c8();
        return;
    }
    if (work->unk4b4 == 1 && work->unk480_24 && func_020180a8(arg0) == 4 && work->unk484 < work->unk480_0) {
        work->unk494_1 = 1;
        arg0->unk10_8 = 2;
        func_02019840(9, 1);
        return;
    }
    if (work->unk4b4 == 2 && work->unk480_24 && func_020189a8() == 10) {
        arg0->unk10_8 = 3;
        work->unk4ac = 0;
        return;
    }
    if (work->unk4b4 == 3 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 3;
            return;
        }
        if (work->unk4b8 == 3) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 4;
                if (!work->unk488_0) {
                    work->unk4b8 = 1;
                }
                return;
            }
            arg0->unk10_8 = 5;
            return;
        }
        if (work->unk4b8 == 2 && func_020189a8() == 3) {
            arg0->unk10_8 = 6;
            work->unk4ac = 0;
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 7;
                return;
            }
            arg0->unk10_8 = 8;
            if (!work->unk488_0) {
                work->unk4b8 = 3;
                func_020189c8(0);
            }
        }
        return;
    }
    if (work->unk4b4 == 4 && work->unk480_24 && func_020189a8() == 1) {
        arg0->unk10_8 = 9;
        return;
    }
    if (work->unk4b4 == 5 && work->unk480_24 && func_020189a8() == 8) {
        arg0->unk10_8 = 10;
        return;
    }
    if (work->unk4b4 == 6 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && work->unk494_12) {
            arg0->unk10_8 = 11;
            arg0->unk4 = 1;
            work->unk494_14 = 1;
            work->unk4ac = 0;
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 12;
                return;
            }
            arg0->unk10_8 = 13;
        }
        return;
    }
    if (work->unk4b4 == 7 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_020189a8() == 4) {
            arg0->unk10_8 = 14;
            work->unk4ac = 0;
            work->unk494_14 = 1;
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 15;
                return;
            }
            arg0->unk10_8 = 16;
        }
        return;
    }
    if (work->unk4b4 == 8 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 3;
        }
        if (work->unk4b8 == 3 && func_020189a8() == 1) {
            arg0->unk10_8 = 17;
            return;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 18;
            work->unk4ac = 0;
            work->unk494_14 = 1;
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 19;
                return;
            }
            arg0->unk10_8 = 20;
        }
        return;
    }
    if (work->unk4b4 == 9 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_020189a8() == 9) {
            work->unk4ac = 0;
            arg0->unk10_8 = 21;
            work->unk494_14 = 1;
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 22;
                return;
            }
            arg0->unk10_8 = 23;
        }
    }
}
