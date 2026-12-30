#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"

extern u32 func_ov011_0227a090(void);
extern u32 func_ov000_021bafe4(void);
extern void func_ov000_021badb0(u32 value);
extern void func_ov000_021baf30(int id, int arg1, int arg2, int arg3);
extern void func_ov000_021bbd74(int mode, int index, int unused);
extern void func_ov000_021b97bc(int index);

void func_ov011_02281734(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_02292508;
    int index;
    Ov000_021be924 *entry;
    u32 value;
    int i;

    index = func_ov011_0227a090() - 1;
    entry = func_ov000_021bc878(index);
    value = func_ov000_021bafe4();
    if (value != 0) {
        func_ov000_021badb0(value);
    }
    for (i = 0; i < 4; i++) {
        entry->unk4[i] = 0;
    }
    switch (ptr->unk2330_13) {
    case 2:
        entry->unk0_4 = 1;
        switch (ptr->unk2330_18) {
        case 0:
            func_ov000_021baf30(index, 7, -1, 0);
            break;
        case 1:
            func_ov000_021baf30(index, 5, ptr->unk2330_23, 0);
            entry->unk0_7 = 1;
            entry->unk4[0] = ptr->unk2330_23 - 1;
            break;
        case 2:
            func_ov000_021baf30(index, 6, ptr->unk2330_23, 0);
            entry->unk0_7 = 2;
            entry->unk4[1] = ptr->unk2330_23 - 1;
            break;
        case 3:
            func_ov000_021baf30(index, 7, -1, 0);
            func_ov000_021baf30(index, 4, ptr->unk2330_23, 1);
            entry->unk0_7 = 4;
            entry->unk4[2] = ptr->unk2330_23 - 1;
            break;
        case 4:
            func_ov000_021baf30(index, 7, ptr->unk2330_23 - 1, 0);
            entry->unk0_7 = 8;
            entry->unk4[3] = ptr->unk2330_23 - 1;
            break;
        }
        break;
    case 3:
        func_ov000_021baf30(index, 7, 7, 0);
        if (ptr->unk2330_18 == 7) {
            entry->unk0_7 = 0x80;
        } else {
            func_ov000_021baf30(index, 9, ptr->unk2330_18, 1);
            entry->unk0_7 = 1 << ptr->unk2330_18;
        }
        entry->unk0_4 = 2;
        break;
    case 4:
        func_ov000_021baf30(index, 7, 8, 0);
        if (ptr->unk2330_18 == 7) {
            entry->unk0_7 = 0x80;
        } else {
            func_ov000_021baf30(index, 9, ptr->unk2330_18, 1);
            entry->unk0_7 = 1 << ptr->unk2330_18;
        }
        entry->unk0_4 = 3;
        break;
    }
    func_ov000_021bbd74(ptr->unk2330_9, func_ov011_0227a090() - 1, 0);
    func_ov000_021b97bc(func_ov011_0227a090() - 1);
    if (ptr->unk2330_13 != 0) {
        entry->unk0_4 = ptr->unk2330_13 - 1;
    } else {
        entry->unk0_4 = 0;
    }
}
