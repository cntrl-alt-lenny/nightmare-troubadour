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
    char pad0[0x480];
    u32 unk480_0 : 16;
    u32 unk480_16 : 8;
    u32 unk480_24 : 1;
    u32 unk480_25 : 7;
    u32 unk484;
    char pad488[0x8];
    u32 unk490_0 : 2;
    u32 unk490_2 : 1;
    u32 unk490_3 : 1;
    u32 unk490_4 : 1;
    u32 unk490_5 : 1;
    u32 unk490_6 : 26;
    u32 unk494_0 : 6;
    u32 unk494_6 : 1;
    u32 unk494_7 : 1;
    u32 unk494_8 : 1;
    u32 unk494_9 : 5;
    u32 unk494_14 : 2;
    u32 unk494_16 : 3;
    u32 unk494_19 : 1;
    u32 unk494_20 : 2;
    u32 unk494_22 : 10;
    char pad498[0x14];
    int unk4ac;
    int unk4b0;
    int unk4b4;
    int unk4b8;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern unsigned int func_02018b18(void);
extern unsigned int func_020180a8(UnkStruct_020180a8 *arg0);
extern void func_020180c8(void);
extern void func_02019840(int a, u32 b);
extern int func_02013010(void);
extern unsigned int func_02018b28(int index);
extern int func_02019af8(void);
extern unsigned int func_020189e0(void);

void func_02015aa4(UnkStruct_020180a8 *arg0) {
    UnkStruct_02019a88 *work = func_02019a88();

    if (work->unk4b4 == 0 && work->unk480_24 && work->unk484 < work->unk480_0 &&
        (int)func_02018b18() >= 12 && func_020180a8(arg0) == 4) {
        arg0->unk10_8 = 1;
        func_020180c8();
        work->unk490_2 = 1;
        func_02019840(6, 1);
    } else if (work->unk4b4 == 1 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 4;
        }
        if (work->unk4b8 == 4 && work->unk484 < work->unk480_0 &&
            func_020180a8(arg0) == 9 && func_02013010() == 3) {
            arg0->unk10_8 = 2;
        } else if (work->unk4b8 == 3) {
            if (func_02018b28(0) == 2) {
                arg0->unk10_8 = 0x6b;
            } else {
                arg0->unk10_8 = 0x6d;
            }
        } else if (work->unk4b8 == 2) {
            arg0->unk10_8 = 3;
        } else if (work->unk4b8 == 1) {
            arg0->unk10_8 = 4;
        }
    } else if (work->unk4b4 == 2 && work->unk480_24) {
        arg0->unk10_8 = 5;
        work->unk490_2 = 0;
        work->unk4b8 = 0;
        work->unk494_19 = 1;
        work->unk494_8 = 0;
        work->unk494_20 = 0;
    } else if (work->unk4b4 == 3 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_02019af8() == 0x23) {
            work->unk4ac = 0;
            work->unk494_14 = 2;
            arg0->unk10_8 = 6;
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 7;
            } else {
                arg0->unk10_8 = 8;
            }
        }
    } else if (work->unk4b4 == 4 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_02019af8() == 0x24) {
            work->unk4ac = 0;
            work->unk494_14 = 2;
            arg0->unk10_8 = 9;
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 10;
            } else {
                arg0->unk10_8 = 11;
            }
        }
    } else if (work->unk4b4 == 5 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_02019af8() == 0x25) {
            arg0->unk10_8 = 12;
            work->unk494_14 = 2;
            work->unk4ac = 0;
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 13;
            } else {
                arg0->unk10_8 = 14;
            }
        }
    } else if (work->unk4b4 == 6 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_02019af8() == 0x26) {
            work->unk4ac = 0;
            work->unk494_14 = 2;
            arg0->unk10_8 = 15;
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 16;
            } else {
                arg0->unk10_8 = 17;
            }
        }
    } else if (work->unk4b4 == 7 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_02019af8() == 0x27) {
            arg0->unk10_8 = 18;
            work->unk494_14 = 2;
            work->unk4ac = 0;
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 19;
                work->unk490_5 = 1;
            } else {
                arg0->unk10_8 = 20;
            }
        }
    } else if (work->unk4b4 == 8 && work->unk480_24) {
        arg0->unk10_8 = 21;
        work->unk494_6 = 1;
    } else if (work->unk4b4 == 9 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 22;
            work->unk494_14 = 2;
            work->unk4ac = 0;
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 23;
            } else {
                arg0->unk10_8 = 24;
            }
        }
    } else if (work->unk4b4 == 10 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 25;
            work->unk494_14 = 2;
            work->unk4ac = 0;
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 26;
            } else {
                arg0->unk10_8 = 27;
            }
        }
    } else if (work->unk4b4 == 11 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            work->unk4ac = 0;
            work->unk494_14 = 2;
            arg0->unk10_8 = 28;
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 29;
            } else {
                arg0->unk10_8 = 30;
            }
        }
    } else if (work->unk4b4 == 12 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 3;
        }
        if (work->unk4b8 == 3) {
            work->unk490_2 = 1;
            work->unk494_6 = 0;
            arg0->unk10_8 = 0x6c;
        } else if (work->unk4b8 == 2) {
            arg0->unk10_8 = 31;
        } else if (work->unk4b8 == 1) {
            arg0->unk10_8 = 32;
        }
    } else if (work->unk4b4 == 13 && work->unk480_24) {
        arg0->unk10_8 = 33;
    } else if (work->unk4b4 == 14 && work->unk480_24) {
        arg0->unk10_8 = 34;
        work->unk490_5 = 0;
        work->unk490_4 = 1;
    }
}
