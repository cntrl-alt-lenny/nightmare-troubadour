#include "../game/ov011_shared.h"

extern u32 func_ov011_02281ad8(void);
extern int func_ov000_021b975c(int id);
extern int func_ov011_0227953c(Ov011_0227269c *list, int message);
extern Ov000_021bb7a0 *func_ov000_021b96c0(int arg0, int index);
extern int func_ov011_02279770(Ov011_02262328 *entry, int message);
extern int func_ov011_02279348(Ov011_02262328 *entry, int message);
extern int func_ov000_021bbacc(int id);

void func_ov011_02278ed0(void)
{
    Ov011_0226d06c *work = &data_ov011_02283eac;
    Ov011_0227269c *list = &data_ov011_022894dc;
    int state = data_ov011_0228feac.unk9f0_8;
    int kind;
    Ov011_02262328 *entry;
    int i;
    int first;
    int loaded;
    int busy;
    int count;
    int start;
    Ov000_021bb7a0 *item;

    if (state <= 0) {
        return;
    }
    if (func_ov011_02281ad8() != 0) {
        return;
    }
    kind = work->unkc9f4_16 - 1;
    first = (u16)list->unk69e4_0 * 8;
    count = func_ov000_021b975c(kind) - first >= 40 ? 40 : func_ov000_021b975c(kind) - first;
    loaded = 0;
    busy = 0;
    start = first % 40;
    list->unk69e4_16 = 0x30;
    list->unk69e8_0 = 0x10;
    work->unkc9f0_8++;
    if (state <= 3) {
        func_ov011_0227953c(list, state);
    }
    if (state == 2) {
        for (i = 0; i < 40; i++) {
            Ov011_02262328 *entry = &list->unk0[(i + start) % 40];
            if (i < count) {
                item = func_ov000_021b96c0(kind, i + first);
                entry->unk29c_0 = item->unk0_19;
                entry->unk0.unkCC = entry->unk298 | ((u16)(i + first) << 16);
                entry->unk29c_4 = i % 8 * 0x18 + 0xb;
                entry->unk29c_12 = i / 8 * 0x1c + 0x10;
                if (entry->unk298 == item->unk0) {
                    entry->unk29c_20 = 1;
                    func_ov011_02279770(entry, 2);
                    func_ov011_02279348(entry, 2);
                } else if (func_ov000_021bbacc(item->unk0) != 0) {
                    entry->unk29c_20 = 1;
                    entry->unk298 = item->unk0;
                    func_ov011_02279770(entry, 1);
                    func_ov011_02279770(entry, -1);
                    func_ov011_02279770(entry, 2);
                    func_ov011_02279348(entry, 2);
                } else {
                    entry->unk29c_20 = 0;
                    func_ov011_02279770(entry, -2);
                    func_ov011_02279348(entry, -2);
                }
            } else {
                entry->unk29c_20 = 1;
                func_ov011_02279770(entry, -2);
                func_ov011_02279348(entry, -2);
            }
        }
    }
    if (state >= 2) {
        for (i = 0; i < count; i++) {
            entry = &list->unk0[(i + start) % 40];
            item = func_ov000_021b96c0(kind, i + first);
            if (entry->unk298 != item->unk0) {
                if (loaded++ < 4) {
                    entry->unk298 = item->unk0;
                    func_ov011_02279770(entry, 1);
                    func_ov011_02279770(entry, -1);
                    busy++;
                }
            } else if (entry->unk29c_20 == 0) {
                entry->unk29c_20 = 1;
                func_ov011_02279770(entry, 2);
                func_ov011_02279348(entry, 2);
                busy++;
            }
        }
    }
    if (busy != 0) {
        return;
    }
    if (state >= 3) {
        work->unkc9f0_8 = 0;
    }
}
