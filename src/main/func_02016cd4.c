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
    u32 unk480 : 16;
    int unk482 : 8;
    u32 unk483_0 : 1;
    u32 unk483_1 : 7;
    u32 unk484;
    char pad488[8];
    u32 unk490_0 : 1;
    u32 unk490_1 : 2;
    u32 unk490_3 : 1;
    u32 unk490_4 : 3;
    u32 unk490_7 : 1;
    u32 unk490_8 : 24;
    u32 unk494_0 : 14;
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
extern int func_020189a8(void);
extern void func_020180c8(void);
extern unsigned int func_020189e0(void);
extern unsigned int func_020180a8(UnkStruct_020180a8 *arg0);

void func_02016cd4(UnkStruct_020180a8 *arg0) {
    UnkStruct_02019a88 *work = func_02019a88();

    if (work->unk4b4 == 0 && work->unk483_0) {
        arg0->unk10_8 = 1;
        work->unk490_0 = 0;
        work->unk494_20 = 1;
        work->unk494_19 = 1;
        return;
    }
    if (work->unk4b4 == 1 && work->unk483_0 && func_020189a8() == 0x31) {
        arg0->unk10_8 = 2;
        return;
    }
    if (work->unk4b4 == 2 && work->unk483_0 && func_020189a8() == 4) {
        arg0->unk10_8 = 3;
        return;
    }
    if (work->unk4b4 == 3 && work->unk483_0 && func_020189a8() == 0x31) {
        arg0->unk10_8 = 4;
        return;
    }
    if (work->unk4b4 == 4 && work->unk483_0 && func_020189a8() == 1) {
        arg0->unk10_8 = 5;
        func_020180c8();
        work->unk490_7 = 1;
        return;
    }
    if (work->unk4b4 == 5 && work->unk483_0 && func_020189a8() == 0x3b) {
        arg0->unk10_8 = 6;
        func_020180c8();
        work->unk490_7 = 0;
        return;
    }
    if (work->unk4b4 == 6 && work->unk483_0 && func_020189a8() == 0x31) {
        arg0->unk10_8 = 7;
        func_020180c8();
        work->unk490_3 = 1;
        return;
    }
    if (work->unk4b4 == 7 && work->unk483_0) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 4;
        }
        if (work->unk4b8 == 4) {
            arg0->unk10_8 = 8;
            func_020180c8();
            return;
        }
        if (work->unk4b8 == 3) {
            arg0->unk10_8 = 0x6f;
            return;
        }
        if (work->unk4b8 == 2) {
            work->unk4ac = 0;
            arg0->unk10_8 = 9;
            work->unk494_14 = 1;
            return;
        }
        if (work->unk4b8 != 1) return;
        if (func_020189e0() == 0) {
            work->unk490_3 = 0;
            work->unk494_19 = 0;
            arg0->unk10_8 = 0xa;
            func_020180c8();
            return;
        }
        arg0->unk10_8 = 0xb;
        return;
    }
    if (work->unk4b4 != 8) return;
    if (!work->unk483_0) return;
    if (func_020180a8(arg0) != 4) return;
    if (work->unk484 >= work->unk480) return;
    arg0->unk10_8 = 0xc;
    func_020180c8();
    work->unk494_20 = 0;
}
