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
    char pad0[0x480];
    unsigned int unk480_0 : 16;
    unsigned int unk480_16 : 8;
    unsigned int unk480_24 : 1;
    unsigned int unk480_25 : 7;
    unsigned int unk484;
    unsigned int unk488_0 : 1;
    unsigned int unk488_1 : 31;
    int unk48c;
    unsigned int unk490;
    unsigned int unk494_0 : 8;
    unsigned int unk494_8 : 1;
    unsigned int unk494_9 : 10;
    unsigned int unk494_19 : 1;
    unsigned int unk494_20 : 12;
    char pad498[0x14];
    int unk4ac;
    int unk4b0;
    int unk4b4;
    int unk4b8;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern unsigned int func_020180a8(UnkStruct_020180a8 *arg0);
extern int func_020189a8(void);
extern unsigned int func_ov000_021c0988(void);
extern void func_02018080(int arg0, int arg1);
extern void func_020189c8(int a);
/* Empty parameter list: one call below passes 0, the other passes nothing. */
extern void func_0201805c();
extern unsigned int func_020189e0(void);

void func_020170f4(UnkStruct_020180a8 *arg0) {
    UnkStruct_02019a88 *work = func_02019a88();

    if (work->unk4b4 == 0 && work->unk480_24 && work->unk484 < work->unk480_0) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_020180a8(arg0) == 9) {
            arg0->unk10_8 = 1;
            work->unk494_19 = 1;
        }
        if (work->unk4b8 == 1) {
            arg0->unk10_8 = 0x68;
        }
        work->unk490 |= 1;
        work->unk494_8 = 0;
        return;
    }
    if (work->unk4b4 == 1 && work->unk480_24) {
        arg0->unk10_8 = 2;
        return;
    }
    if (work->unk4b4 == 2 && work->unk480_24) {
        arg0->unk10_8 = 3;
        return;
    }
    if (work->unk4b4 == 3 && work->unk480_24 && func_020189a8() == 0x12) {
        arg0->unk10_8 = 4;
        return;
    }
    if (work->unk4b4 == 4 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            if (func_ov000_021c0988() == 0) {
                arg0->unk10_8 = 5;
                work->unk4ac = 0;
                return;
            }
            func_02018080(3, 0);
            func_020189c8(0);
            func_0201805c(0);
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 6;
                if (work->unk488_0 == 0) {
                    func_020189c8(0);
                }
                return;
            }
            arg0->unk10_8 = 7;
            if (work->unk488_0 == 0) {
                func_02018080(2, 0);
                func_020189c8(0);
            }
        }
        return;
    }
    if (work->unk4b4 == 5 && work->unk480_24 && func_020189a8() == 0x12) {
        arg0->unk10_8 = 4;
        return;
    }
    if (work->unk4b4 == 6 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            if (func_ov000_021c0988() == 0) {
                work->unk4ac = 0;
                arg0->unk10_8 = 8;
                return;
            }
            func_02018080(5, 0);
            func_020189c8(0);
            func_0201805c();
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 9;
                if (work->unk488_0 == 0) {
                    func_020189c8(0);
                }
                return;
            }
            arg0->unk10_8 = 10;
            if (work->unk488_0 == 0) {
                func_02018080(4, 0);
                func_020189c8(0);
            }
        }
        return;
    }
    if (work->unk4b4 == 7 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 11;
            return;
        }
        arg0->unk10_8 = 0x75;
        if (work->unk488_0 == 0) {
            work->unk494_19 = 0;
        }
    }
}
