typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x4b0];
    int unk4b0;
} UnkStruct_02019a88;

typedef struct {
    u8 pad0[0xa];
    u16 unka;
    u8 padc[0x10];
} UnkStruct_02019ac0;

extern UnkStruct_02019a88 *func_02019a88(void);
extern unsigned int func_02018b18(void);
extern void func_02019840(int a, u32 b);
extern u8 *func_02019ac0(int id);
extern int func_02019048(int id);

void func_02019394(void) {
    UnkStruct_02019a88 *state = func_02019a88();
    UnkStruct_02019ac0 *info;

    if (func_02018b18() == 10) {
        func_02019840(10, 1);
    }
    if (func_02018b18() == 10) {
        func_02019840(11, 1);
    }
    /* signed comparison in the original */
    if (state->unk4b0 == 10 && (int)func_02018b18() >= 23) {
        func_02019840(13, 1);
    }
    if (state->unk4b0 == 10 && (int)func_02018b18() >= 24) {
        func_02019840(14, 1);
    }

    info = (UnkStruct_02019ac0 *)func_02019ac0(1);
    if (info->unka == func_02019048(1)) {
        func_02019840(15, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(2);
    if (info->unka == func_02019048(2)) {
        func_02019840(16, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(3);
    if (info->unka == func_02019048(3)) {
        func_02019840(17, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(4);
    if (info->unka == func_02019048(4)) {
        func_02019840(18, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(5);
    if (info->unka == func_02019048(5)) {
        func_02019840(19, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(8);
    if (info->unka == func_02019048(8)) {
        func_02019840(20, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(9);
    if (info->unka == func_02019048(9)) {
        func_02019840(21, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(10);
    if (info->unka == func_02019048(10)) {
        func_02019840(22, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(11);
    if (info->unka == func_02019048(11)) {
        func_02019840(23, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(13);
    if (info->unka == func_02019048(13)) {
        func_02019840(24, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(17);
    if (info->unka == func_02019048(17)) {
        func_02019840(25, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(19);
    if (info->unka == func_02019048(19)) {
        func_02019840(26, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(20);
    if (info->unka == func_02019048(20)) {
        func_02019840(27, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(21);
    if (info->unka == func_02019048(21)) {
        func_02019840(28, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(22);
    if (info->unka == func_02019048(22)) {
        func_02019840(29, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(23);
    if (info->unka == func_02019048(23)) {
        func_02019840(30, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(24);
    if (info->unka == func_02019048(24)) {
        func_02019840(31, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(25);
    if (info->unka == func_02019048(25)) {
        func_02019840(32, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(28);
    if (info->unka == func_02019048(28)) {
        func_02019840(33, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(32);
    if (info->unka == func_02019048(32)) {
        func_02019840(34, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(33);
    if (info->unka == func_02019048(33)) {
        func_02019840(35, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(34);
    if (info->unka == func_02019048(34)) {
        func_02019840(36, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019ac0(40);
    if (info->unka == func_02019048(40)) {
        func_02019840(37, 1);
    }
}
