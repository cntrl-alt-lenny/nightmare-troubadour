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
    u32 unk488_0 : 1;
    u32 unk488_1 : 31;
    int unk48c;
    u32 unk490_0 : 1;
    u32 unk490_1 : 1;
    u32 unk490_2 : 30;
    u32 unk494_0 : 8;
    u32 unk494_8 : 1;
    u32 unk494_9 : 1;
    u32 unk494_10 : 1;
    u32 unk494_11 : 1;
    u32 unk494_12 : 2;
    u32 unk494_14 : 2;
    u32 unk494_16 : 16;
    char pad498[0x14];
    int unk4ac;
    int unk4b0;
    u32 unk4b4;
    int unk4b8;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern int func_02019af8(void);
extern unsigned int func_020189e0(void);
extern void func_02019208(int id);
extern void func_020180c8(void);
extern unsigned int func_02018b18(void);
extern unsigned int func_020180a8(UnkStruct_020180a8 *arg0);
extern int func_02012ff4(void);

void func_020175d0(UnkStruct_020180a8 *arg0) {
    UnkStruct_02019a88 *work = func_02019a88();

    if (work->unk4b4 == 0 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_02019af8() == 4) {
            arg0->unk10_8 = 1;
            work->unk4ac = 0;
            return;
        }
        if (work->unk4b8 != 1) return;
        if (func_020189e0() == 0) {
            arg0->unk10_8 = 2;
        } else {
            arg0->unk10_8 = 3;
        }
    } else if (work->unk4b4 <= 1 && work->unk480_24 && (work->unk494_10 || work->unk494_11)) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 4;
            work->unk4ac = 0;
            arg0->unk4 = 1;
            work->unk494_11 = 1;
            work->unk494_14 = 1;
            if (!work->unk488_0) {
                func_02019208(0x21);
            }
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 5;
                arg0->unk4 = 0;
            } else {
                arg0->unk10_8 = 6;
            }
            if (!work->unk488_0) {
                work->unk494_11 = 0;
            }
            func_020180c8();
            work->unk490_1 = 1;
        }
        work->unk4b4 = 1;
    } else if (work->unk4b4 == 2 && work->unk480_24 && work->unk484 < work->unk480_0 && (work->unk494_10 || work->unk494_11)) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 7;
            work->unk4ac = 0;
            arg0->unk4 = 1;
            work->unk494_14 = 1;
            work->unk494_11 = 1;
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 8;
                arg0->unk4 = 0;
                if (!work->unk488_0) {
                    work->unk494_10 = 0;
                }
            } else {
                arg0->unk10_8 = 9;
            }
            if (!work->unk488_0) {
                work->unk494_11 = 0;
            }
            func_020180c8();
            work->unk490_1 = 0;
        }
    } else if (work->unk4b4 == 3 && work->unk480_24 && work->unk484 < work->unk480_0 && (work->unk494_9 || work->unk494_11)) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 10;
            work->unk4ac = 0;
            arg0->unk4 = 1;
            work->unk494_14 = 1;
            work->unk494_11 = 1;
            if (!work->unk488_0) {
                func_02019208(0x20);
            }
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 11;
                arg0->unk4 = 0;
            } else {
                arg0->unk10_8 = 12;
            }
            if (!work->unk488_0) {
                work->unk494_11 = 0;
            }
            func_020180c8();
        }
    } else if (work->unk4b4 == 4 && work->unk480_24) {
        if ((int)func_02018b18() < 8) return;
        if (func_020180a8(arg0) != 4) return;
        if (func_02012ff4() != 0) return;
        arg0->unk10_8 = 13;
        func_020180c8();
        work->unk494_8 = 1;
    }
}
