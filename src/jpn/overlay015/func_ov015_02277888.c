#include "../game/main_shared.h"
#include "../game/ov015_shared.h"
#include "../game/ov015_entry.h"

typedef struct {
    u32 x : 9;
    u32 y : 9;
    u32 width : 7;
    u32 height : 7;
    u32 type : 4;
    u32 unk4_4 : 8;
    u32 unk4_12 : 2;
    u32 unk4_14 : 18;
} Ov015Placement;

extern int data_ov015_0227f104;
extern Ov015Placement data_ov015_0227e48c[][16];
extern void func_ov015_02278acc(Ov015Entry *entry, int type, int x, int y, int width, int height);
extern void func_ov015_02279674(Ov015Entry *entry, u32 value);
extern int func_0201362c(void);
extern int func_02017ef0(void);
extern Main_02019a88 *func_02019880(void);
extern void func_ov015_02277cc4(void);

int func_ov015_02277888(void) {
    Ov015Work *work = &data_ov015_0227f108;
    int count = 0;
    Ov015Entry *entry = data_ov015_02280084;
    Ov015Placement *placement;
    int flags;

    data_ov015_0227f104 = 0;
    placement = data_ov015_0227e48c[data_ov015_02280108.unk494_0];
    while (placement->type != 13) {
        func_ov015_02278acc(entry, placement->type, placement->x << 12, placement->y << 12, placement->width, placement->height);
        if (placement->unk4_4 != 0) {
            func_ov015_02279674(entry, placement->unk4_4);
        }
        if (placement->unk4_12 != 3) {
            func_ov015_02279628(entry, placement->unk4_12);
        }
        placement++;
        entry++;
        count++;
    }
    func_0201362c();
    flags = func_02017ef0();
    if ((flags & 1) && work->unk1494_0 == 0) {
        func_ov015_02278acc(entry, 6, 0x1ab000, 0x147000, 0x20, 0x20);
        entry++;
        count++;
    }
    if ((flags & 2) && work->unk1494_0 == 0) {
        func_ov015_02278acc(entry, 7, 0x1cf000, 0x28000, 0x20, 0x20);
        entry++;
        count++;
    }
    if ((flags & 4) && work->unk1494_0 == 1) {
        func_ov015_02278acc(entry, 8, 0x31000, 0x2f000, 0x20, 0x20);
        entry++;
        count++;
    }
    if ((flags & 8) && work->unk1494_0 == 0) {
        func_ov015_02278acc(entry, 9, 0x109000, 0x51000, 0x20, 0x20);
        entry++;
        count++;
    }
    if ((flags & 0x10) && work->unk1494_0 == 1) {
        func_ov015_02278acc(entry, 10, 0x7c000, 0x126000, 0x20, 0x20);
        entry++;
        count++;
    }
    if ((flags & 0x20) && work->unk1494_0 == 1) {
        func_ov015_02278acc(entry, 11, 0xf5000, 0x1d6000, 0x20, 0x20);
        entry++;
        count++;
    }
    if ((flags & 0x40) && work->unk1494_0 == 1) {
        func_ov015_02278acc(entry, 11, 0xf5000, 0x1d6000, 0x20, 0x20);
        entry++;
        count++;
    }
    if (func_02019880()->unk494_4) {
        switch (work->unk1494_0) {
        case 0:
            func_ov015_02278acc(entry, 3, 0xa1000, 0x11e000, 0x20, 0x20);
            entry++;
            count++;
            break;
        case 1:
            func_ov015_02278acc(entry, 3, 0x100000, 0x100000, 0x20, 0x20);
            entry++;
            count++;
            break;
        }
    }
    if ((flags & 0x80) && work->unk1494_0 == 0) {
        func_ov015_02278acc(entry, 4, 0x17b000, 0x14a000, 0x20, 0x20);
        entry++;
        count++;
    }
    if ((flags & 0x100) && work->unk1494_0 == 0) {
        func_ov015_02278acc(entry, 4, 0x89000, 0x6f000, 0x20, 0x20);
        count++;
    }
    work->unk1490 = count;
    work->unk1491 = count;
    func_ov015_02277cc4();
    return 1;
}
