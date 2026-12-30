#include "../game/main_shared.h"
typedef struct {
    u8 pad0[0xa];
    u16 unka;
    u8 padc[0x10];
} UnkStruct_02019ac0;

extern Main_02019a88 *func_020198c8(void);
extern unsigned int func_02018958(void);
extern void func_02019680(int a, u32 b);
extern u8 *func_02019900(int id);
extern int func_02018e88(int id);

void func_020191d4(void) {
    Main_02019a88 *state = func_020198c8();
    UnkStruct_02019ac0 *info;

    if (func_02018958() == 10) {
        func_02019680(10, 1);
    }
    if (func_02018958() == 10) {
        func_02019680(11, 1);
    }
    /* signed comparison in the original */
    if (state->unk4b0 == 10 && (int)func_02018958() >= 23) {
        func_02019680(13, 1);
    }
    if (state->unk4b0 == 10 && (int)func_02018958() >= 24) {
        func_02019680(14, 1);
    }

    info = (UnkStruct_02019ac0 *)func_02019900(1);
    if (info->unka == func_02018e88(1)) {
        func_02019680(15, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(2);
    if (info->unka == func_02018e88(2)) {
        func_02019680(16, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(3);
    if (info->unka == func_02018e88(3)) {
        func_02019680(17, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(4);
    if (info->unka == func_02018e88(4)) {
        func_02019680(18, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(5);
    if (info->unka == func_02018e88(5)) {
        func_02019680(19, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(8);
    if (info->unka == func_02018e88(8)) {
        func_02019680(20, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(9);
    if (info->unka == func_02018e88(9)) {
        func_02019680(21, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(10);
    if (info->unka == func_02018e88(10)) {
        func_02019680(22, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(11);
    if (info->unka == func_02018e88(11)) {
        func_02019680(23, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(13);
    if (info->unka == func_02018e88(13)) {
        func_02019680(24, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(17);
    if (info->unka == func_02018e88(17)) {
        func_02019680(25, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(19);
    if (info->unka == func_02018e88(19)) {
        func_02019680(26, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(20);
    if (info->unka == func_02018e88(20)) {
        func_02019680(27, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(21);
    if (info->unka == func_02018e88(21)) {
        func_02019680(28, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(22);
    if (info->unka == func_02018e88(22)) {
        func_02019680(29, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(23);
    if (info->unka == func_02018e88(23)) {
        func_02019680(30, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(24);
    if (info->unka == func_02018e88(24)) {
        func_02019680(31, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(25);
    if (info->unka == func_02018e88(25)) {
        func_02019680(32, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(28);
    if (info->unka == func_02018e88(28)) {
        func_02019680(33, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(32);
    if (info->unka == func_02018e88(32)) {
        func_02019680(34, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(33);
    if (info->unka == func_02018e88(33)) {
        func_02019680(35, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(34);
    if (info->unka == func_02018e88(34)) {
        func_02019680(36, 1);
    }
    info = (UnkStruct_02019ac0 *)func_02019900(40);
    if (info->unka == func_02018e88(40)) {
        func_02019680(37, 1);
    }
}
