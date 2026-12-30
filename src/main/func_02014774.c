typedef struct {
    unsigned char pad0[0x480];
    unsigned int unk480_0 : 24;
    unsigned int unk480_24 : 1;
    unsigned int unk480_25 : 7;
    unsigned char pad484[4];
    unsigned int unk488_0 : 1;
    unsigned int unk488_1 : 31;
    unsigned char pad48c[4];
    unsigned int unk490_0 : 6;
    unsigned int unk490_6 : 1;
    unsigned int unk490_7 : 25;
    unsigned int unk494_0 : 7;
    unsigned int unk494_7 : 1;
    unsigned int unk494_8 : 5;
    unsigned int unk494_13 : 1;
    unsigned int unk494_14 : 2;
    unsigned int unk494_16 : 1;
    unsigned int unk494_17 : 15;
    unsigned char pad498[0x14];
    int unk4ac;
    unsigned char pad4b0[4];
    int unk4b4;
    int unk4b8;
} UnkStruct_02019a88;

typedef struct {
    unsigned char pad0[4];
    int unk4;
    unsigned char pad8[8];
    unsigned int unk10_0 : 8;
    unsigned int unk10_8 : 16;
    unsigned int unk10_24 : 8;
} UnkStruct_02014774;

typedef struct {
    unsigned char pad0[0xb88];
    int unkb88;
} Struct_02094160;

extern Struct_02094160 gSharedState;
extern UnkStruct_02019a88 *func_02019a88(void);
extern int func_020189a8(void);
extern unsigned int func_ov000_021c0988(void);
extern void func_02018080(int arg0, int arg1);
extern void func_020189c8(int a);
extern unsigned int func_020189e0(void);

void func_02014774(UnkStruct_02014774 *arg0) {
    UnkStruct_02019a88 *work = func_02019a88();

    if (work->unk4b4 == 0 && work->unk480_24 && func_020189a8() == 4) {
        arg0->unk10_8 = 1;
    } else if (work->unk4b4 == 1 && work->unk480_24 && func_020189a8() == 1) {
        arg0->unk10_8 = 2;
    } else if (work->unk4b4 == 2 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 3;
        }
        if (work->unk4b8 == 3 && func_020189a8() == 4) {
            arg0->unk10_8 = 3;
            work->unk4ac = 0;
            work->unk494_16 = 1;
        } else if (work->unk4b8 == 2) {
            if (func_ov000_021c0988() == 0) {
                func_02018080(2, 1);
                func_020189c8(0);
            } else {
                func_02018080(2, 3);
                func_020189c8(0);
            }
        } else if (work->unk4b8 == 1) {
            work->unk494_13 = 1;
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 4;
                if (!work->unk488_0) {
                    arg0->unk4 = 0x400;
                }
            } else if (func_020189e0() == 2) {
                work->unk494_13 = 0;
                arg0->unk10_8 = 6;
            } else {
                arg0->unk10_8 = 5;
                if (!work->unk488_0) {
                    arg0->unk4 = 0x400;
                }
            }
        }
    } else if (work->unk4b4 == 3 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_020189a8() == 7) {
            arg0->unk10_8 = 7;
            work->unk4ac = 0;
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                if (gSharedState.unkb88 != 0) {
                    arg0->unk10_8 = 9;
                } else {
                    arg0->unk10_8 = 8;
                    if (!work->unk488_0) {
                        func_02018080(3, 3);
                        func_020189c8(0);
                    }
                }
            } else {
                work->unk494_13 = 1;
                arg0->unk10_8 = 10;
                if (!work->unk488_0) {
                    arg0->unk4 = 0x400;
                }
            }
        }
    } else if (work->unk4b4 == 4 && work->unk480_24) {
        arg0->unk10_8 = 11;
        arg0->unk4 = 0x800;
        work->unk494_7 = 1;
    } else if (work->unk4b4 == 5 && work->unk480_24) {
        arg0->unk10_8 = 12;
        work->unk490_6 = 1;
        arg0->unk4 = 0x1000;
        if (!work->unk488_0) {
            work->unk494_7 = 0;
        }
    }
}
