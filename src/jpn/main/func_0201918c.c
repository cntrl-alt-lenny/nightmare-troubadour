#include "../game/main_shared.h"
typedef struct {
    u8 pad0[0xa];
    u16 unka;
    u8 padc[0x10];
} UnkStruct_02019ac0;

extern Main_02019a88 *func_02019880(void);
extern unsigned int func_02018910(void);
extern void func_02019638(int a, u32 b);
extern u8 *func_020198b8(int id);
extern int func_02018e40(int id);

void func_0201918c(void) {
    Main_02019a88 *state = func_02019880();
    UnkStruct_02019ac0 *info;

    if (func_02018910() == 10) {
        func_02019638(10, 1);
    }
    if (func_02018910() == 10) {
        func_02019638(11, 1);
    }
    /* signed comparison in the original */
    if (state->unk4b0 == 10 && (int)func_02018910() >= 23) {
        func_02019638(13, 1);
    }
    if (state->unk4b0 == 10 && (int)func_02018910() >= 24) {
        func_02019638(14, 1);
    }

    info = (UnkStruct_02019ac0 *)func_020198b8(1);
    if (info->unka == func_02018e40(1)) {
        func_02019638(15, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(2);
    if (info->unka == func_02018e40(2)) {
        func_02019638(16, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(3);
    if (info->unka == func_02018e40(3)) {
        func_02019638(17, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(4);
    if (info->unka == func_02018e40(4)) {
        func_02019638(18, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(5);
    if (info->unka == func_02018e40(5)) {
        func_02019638(19, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(8);
    if (info->unka == func_02018e40(8)) {
        func_02019638(20, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(9);
    if (info->unka == func_02018e40(9)) {
        func_02019638(21, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(10);
    if (info->unka == func_02018e40(10)) {
        func_02019638(22, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(11);
    if (info->unka == func_02018e40(11)) {
        func_02019638(23, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(13);
    if (info->unka == func_02018e40(13)) {
        func_02019638(24, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(17);
    if (info->unka == func_02018e40(17)) {
        func_02019638(25, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(19);
    if (info->unka == func_02018e40(19)) {
        func_02019638(26, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(20);
    if (info->unka == func_02018e40(20)) {
        func_02019638(27, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(21);
    if (info->unka == func_02018e40(21)) {
        func_02019638(28, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(22);
    if (info->unka == func_02018e40(22)) {
        func_02019638(29, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(23);
    if (info->unka == func_02018e40(23)) {
        func_02019638(30, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(24);
    if (info->unka == func_02018e40(24)) {
        func_02019638(31, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(25);
    if (info->unka == func_02018e40(25)) {
        func_02019638(32, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(28);
    if (info->unka == func_02018e40(28)) {
        func_02019638(33, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(32);
    if (info->unka == func_02018e40(32)) {
        func_02019638(34, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(33);
    if (info->unka == func_02018e40(33)) {
        func_02019638(35, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(34);
    if (info->unka == func_02018e40(34)) {
        func_02019638(36, 1);
    }
    info = (UnkStruct_02019ac0 *)func_020198b8(40);
    if (info->unka == func_02018e40(40)) {
        func_02019638(37, 1);
    }
}
