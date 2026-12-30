typedef struct {
    unsigned char pad0[0x10];
    unsigned int unk10_0 : 8;
    unsigned int unk10_8 : 16;
    unsigned int unk10_24 : 8;
} UnkStruct_020180a8;

typedef struct {
    unsigned char pad0[0x480];
    unsigned int unk480_0 : 24;
    unsigned int unk480_24 : 1;
    unsigned int unk480_25 : 7;
    unsigned char pad484[4];
    unsigned int unk488_0 : 1;
    unsigned int unk488_1 : 31;
    unsigned char pad48c[4];
    unsigned int unk490_0 : 2;
    unsigned int unk490_2 : 1;
    unsigned int unk490_3 : 1;
    unsigned int unk490_4 : 1;
    unsigned int unk490_5 : 27;
    unsigned int unk494_0 : 2;
    unsigned int unk494_2 : 1;
    unsigned int unk494_3 : 1;
    unsigned int unk494_4 : 1;
    unsigned int unk494_5 : 1;
    unsigned int unk494_6 : 8;
    unsigned int unk494_14 : 2;
    unsigned int unk494_16 : 3;
    unsigned int unk494_19 : 1;
    unsigned int unk494_20 : 12;
    unsigned char pad498[0x14];
    int unk4ac;
    unsigned char pad4b0[4];
    int unk4b4;
    int unk4b8;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern int func_020189a8(void);
extern unsigned int func_ov000_021c0988(void);
extern void func_02018080(int arg0, int arg1);
extern void func_020189c8(int a);
extern void func_0201805c(void);
extern unsigned int func_020189e0(void);
extern unsigned int func_020180a8(UnkStruct_020180a8 *arg0);
extern void func_020180c8(void);
extern void func_02019840(int a, unsigned int b);

void func_02015290(UnkStruct_020180a8 *arg0) {
    UnkStruct_02019a88 *work = func_02019a88();

    if (work->unk4b4 == 0 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 1;
            if (!work->unk488_0) {
                work->unk494_19 = 0;
            }
        } else if (work->unk4b8 == 1) {
            arg0->unk10_8 = 0x6a;
            work->unk494_19 = 1;
        }
    } else if (work->unk4b4 == 1 && work->unk480_24) {
        work->unk490_2 = 0;
        work->unk490_4 = 0;
        arg0->unk10_8 = 2;
    } else if (work->unk4b4 == 2 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 3;
        } else if (work->unk4b8 == 1) {
            if (func_020189a8() == 0x12) {
                arg0->unk10_8 = 4;
            }
        }
    } else if (work->unk4b4 == 3 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            if (func_ov000_021c0988() == 0) {
                arg0->unk10_8 = 5;
                work->unk4ac = 0;
            } else {
                func_02018080(2, 1);
                func_020189c8(0);
                func_0201805c();
            }
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 6;
                if (!work->unk488_0) {
                    func_020189c8(0);
                }
            } else {
                arg0->unk10_8 = 7;
                if (!work->unk488_0) {
                    func_02018080(2, 2);
                    func_020189c8(0);
                }
            }
        }
    } else if (work->unk4b4 == 4 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 8;
            work->unk4ac = 0;
            work->unk494_14 = 0;
        } else if (work->unk4b8 == 1) {
            arg0->unk10_8 = 9;
        }
    } else if (work->unk4b4 == 5 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 3;
        }
        if (work->unk4b8 == 3 && func_020189a8() == 0x12) {
            arg0->unk10_8 = 4;
        } else if (work->unk4b8 == 2) {
            if (func_ov000_021c0988() == 0) {
                arg0->unk10_8 = 0xa;
                work->unk4ac = 0;
            } else {
                func_02018080(5, 3);
                func_020189c8(0);
                func_0201805c();
            }
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 0xb;
            } else {
                arg0->unk10_8 = 7;
                if (!work->unk488_0) {
                    func_02018080(5, 4);
                    func_020189c8(0);
                }
            }
        }
    } else if (work->unk4b4 == 6 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 0xd;
            work->unk4ac = 0;
            work->unk494_14 = 0;
        } else if (work->unk4b8 == 1) {
            arg0->unk10_8 = 0xe;
        }
    } else if (work->unk4b4 == 7 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 3;
        }
        if (work->unk4b8 == 3 && func_020189a8() == 0x12) {
            arg0->unk10_8 = 4;
        } else if (work->unk4b8 == 2) {
            if (func_ov000_021c0988() == 0) {
                arg0->unk10_8 = 0xf;
                work->unk4ac = 0;
            } else {
                func_02018080(7, 3);
                func_020189c8(0);
            }
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 0x10;
            } else {
                arg0->unk10_8 = 7;
                if (!work->unk488_0) {
                    func_02018080(7, 4);
                    func_020189c8(0);
                }
            }
        }
    } else if (work->unk4b4 == 8 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 3;
        }
        if (work->unk4b8 == 3) {
            arg0->unk10_8 = 0x12;
        } else if (work->unk4b8 == 2) {
            arg0->unk10_8 = 0x75;
            work->unk494_4 = 1;
        } else if (work->unk4b8 == 1) {
            if (func_020180a8(arg0) == 9) {
                arg0->unk10_8 = 0x67;
            }
        }
    } else if (work->unk4b4 == 9 && work->unk480_24) {
        arg0->unk10_8 = 0x13;
        func_020180c8();
        work->unk494_5 = 1;
        if (!work->unk488_0) {
            work->unk494_19 = 0;
        }
        func_02019840(7, 1);
        func_02019840(8, 1);
        work->unk494_2 = 1;
    }
}
