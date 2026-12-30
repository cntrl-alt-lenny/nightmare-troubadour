typedef struct {
    int unk0;
    int unk4;
    unsigned int unk8_0 : 4;
    unsigned int unk8_4 : 28;
    int unkc;
    unsigned int unk10_0 : 8;
    unsigned int unk10_8 : 16;
    unsigned int unk10_24 : 8;
} UnkStruct_020180a8;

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
    unsigned int unk494_0 : 4;
    unsigned int unk494_4 : 1;
    unsigned int unk494_5 : 3;
    unsigned int unk494_8 : 1;
    unsigned int unk494_9 : 5;
    unsigned int unk494_14 : 2;
    unsigned int unk494_16 : 4;
    unsigned int unk494_20 : 2;
    unsigned int unk494_22 : 10;
    unsigned char pad498[0x14];
    int unk4ac;
    unsigned char pad4b0[0x4];
    int unk4b4;
    int unk4b8;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern int func_02013010(void);
extern unsigned int func_020180a8(UnkStruct_020180a8 *arg0);
extern int func_020189a8(void);
extern unsigned int func_020189e0(void);
extern void func_020189c8(int a);
extern void func_02018080(int arg0, int arg1);
extern int rand(void);
extern void func_020180c8(void);

void func_0201652c(UnkStruct_020180a8 *arg0) {
    UnkStruct_02019a88 *work = func_02019a88();

    if (work->unk4b4 == 0 && work->unk480_24 && work->unk484 < work->unk480_0) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 4;
        }
        if (work->unk4b8 == 4 && func_02013010() == 0 && func_020180a8(arg0) == 4) {
            arg0->unk10_8 = 1;
            work->unk494_4 = 1;
            return;
        }
        if (work->unk4b8 == 3) {
            arg0->unk10_8 = 0x75;
            return;
        }
        if (work->unk4b8 == 2 && func_020180a8(arg0) == 9) {
            arg0->unk10_8 = 0x72;
            return;
        }
        if (work->unk4b8 != 1) {
            return;
        }
        arg0->unk10_8 = 2;
        return;
    }
    if (work->unk4b4 == 1 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_020189a8() == 10) {
            work->unk4ac = 0;
            arg0->unk10_8 = 3;
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 4;
            } else {
                arg0->unk10_8 = 5;
            }
            if (!work->unk488_0) {
                func_020189c8(0);
            }
        }
        return;
    }
    if (work->unk4b4 == 2 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 4;
        }
        if (work->unk4b8 == 4 && func_020189a8() == 10) {
            arg0->unk10_8 = 6;
            work->unk4ac = 0;
            return;
        }
        if (work->unk4b8 == 3) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 7;
                if (!work->unk488_0) {
                    func_020189c8(0);
                }
            } else {
                arg0->unk10_8 = 9;
                if (!work->unk488_0) {
                    func_02018080(2, 5);
                    func_020189c8(0);
                }
            }
            return;
        }
        if (work->unk4b8 == 2 && func_020189a8() == 10) {
            arg0->unk10_8 = 6;
            work->unk4ac = 0;
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 8;
                if (!work->unk488_0) {
                    func_020189c8(0);
                }
            } else {
                arg0->unk10_8 = 9;
                if (!work->unk488_0) {
                    func_02018080(2, 3);
                    func_020189c8(0);
                }
                work->unk484 = 0;
            }
        }
        return;
    }
    if (work->unk4b4 == 3 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
            work->unk484 = 0;
        }
        if (work->unk4b8 == 2 && func_020189a8() == 40) {
            if (rand() * 100 / 32768 < 50 && work->unk484 < 2) {
                arg0->unk10_8 = 10;
                func_020189c8(0);
                if (!work->unk488_0) {
                    work->unk4b8++;
                    work->unk484++;
                }
            } else {
                if (work->unk484 != 0) {
                    arg0->unk10_8 = 12;
                } else {
                    arg0->unk10_8 = 11;
                }
                if (!work->unk488_0) {
                    work->unk484++;
                }
                work->unk494_14 = 1;
                work->unk484 = 0;
                work->unk4ac = 0;
            }
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 13;
                func_020180c8();
                func_020180c8();
            } else {
                arg0->unk10_8 = 10;
                work->unk484 = 1;
                work->unk484++;
            }
            work->unk494_8 = 1;
            work->unk494_20 = 2;
        }
    }
}
