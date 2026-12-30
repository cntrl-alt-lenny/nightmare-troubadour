#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"

typedef struct {
    u8 unk0[4][2];
} Ov011_0226bf30;

extern const Ov011_0226bf30 data_ov011_02280b90;

extern u32 func_ov011_02277eb0(void);
extern int func_ov011_02274104(Ov000Object *model, int arg1, int index, int arg3);
extern void func_ov000_021b94c4(Ov000Object *self, int x, int y);
extern void func_ov000_021b94a8(Ov000Object *self, int x, int y);
extern void func_ov000_021b94e0(Ov000Object *self, u32 value);

int func_ov011_0227a38c(void) {
    Ov011_02279a78 *work = &data_ov011_0228e6d8;
    Ov000_021be924 *entry = func_ov000_021bc77c(func_ov011_02277eb0() - 1);
    int kind;
    int x;
    int mask;
    u8 *values;
    int rest;
    Ov000Object *obj;
    Ov000Object *next;
    int bit;
    int i;
    u32 j;

    for (j = 0; j < 7; j++) {
        func_ov000_021b9508(&work->unk1238[j], 0);
    }

    if (entry->unk0_0) {
        obj = &work->unk1238[0];
        func_ov011_02274104(obj, 0, 3, entry->unk0_0 - 1);
        func_ov000_021b9508(obj, 1);
        func_ov000_021b94c4(obj, 0xa8000, 0x7800);
    }

    kind = entry->unk0_4;
    mask = entry->unk0_7;
    values = entry->unk4;
    x = 0;
    if (kind == 0) {
        return 1;
    }

    obj = &work->unk1238[6];
    func_ov011_02274104(obj, 0, 0x30, 0);
    func_ov000_021b9508(obj, 1);
    func_ov000_021b94a8(obj, 0xd0000, 0);

    obj = &work->unk1238[1];
    {
        Ov011_0226bf30 table = data_ov011_02280b90;
        u8 *pair = table.unk0[kind];
        func_ov011_02274104(obj, 0, pair[0], pair[1]);
    }
    func_ov000_021b9508(obj, 1);
    func_ov000_021b94c4(obj, 0xd8000, 0x7800);

    x += 0x10;
    bit = 1;
    next = &work->unk1238[2];
    rest = mask;
    for (i = 0; ; i++) {
        int index = -1;
        int value = 0;

        if (rest == 0) {
            break;
        }
        switch (kind) {
        case 0:
            index = 0x34;
            break;
        case 1:
            switch (bit & mask) {
            case 1:
                index = 0;
                value = values[i];
                break;
            case 2:
                index = 2;
                value = values[i];
                break;
            case 4:
                index = 0x31;
                value = values[i];
                break;
            case 8:
                index = 0x32;
                value = values[i];
                break;
            }
            break;
        case 2:
        case 3:
            switch (bit & mask) {
            case 0x20:
                index = 1;
                value = 4;
                break;
            case 8:
                index = 1;
                value = 2;
                break;
            case 4:
                index = 1;
                value = 1;
                break;
            case 0x40:
                index = 1;
                value = 5;
                break;
            case 2:
                index = 1;
                break;
            case 0x10:
                index = 1;
                value = 3;
                break;
            case 1:
                index = 0x35;
                break;
            }
            break;
        }

        if (index >= 0 && (bit & mask)) {
            func_ov011_02274104(next, 0, index, value);
            func_ov000_021b94e0(next, 1);
            func_ov000_021b9508(next, 1);
            func_ov000_021b94c4(next, (x + 0xd8) << 12, 0x7800);
            x += 0x10;
            next++;
        }
        rest >>= 1;
        bit <<= 1;
    }
    return 1;
}
