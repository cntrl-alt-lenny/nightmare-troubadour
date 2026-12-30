typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 16;
    u32 unk0_16 : 3;
    u32 unk0_19 : 8;
    u32 unk0_27 : 5;
} Unk_021bb7a0;

typedef struct {
    char pad0[0xcc];
    u32 unkcc;
    char padd0[0x1c8];
    u16 unk298;
    u16 unk29a;
    u32 unk29c_0 : 4;
    u32 unk29c_4 : 8;
    u32 unk29c_12 : 8;
    u32 unk29c_20 : 1;
    u32 unk29c_21 : 11;
} Entry;

typedef struct {
    Entry unk0[40];
    char pad6900[0xe4];
    u32 unk69e4_0 : 16;
    u32 unk69e4_16 : 9;
    u32 unk69e4_25 : 7;
    u32 unk69e8_0 : 9;
    u32 unk69e8_9 : 4;
    u32 unk69e8_13 : 19;
} Ov011_0227269c;

typedef struct {
    char pad0[0xc9f0];
    u32 unkc9f0_0 : 8;
    u32 unkc9f0_8 : 4;
    u32 unkc9f0_12 : 20;
    u32 unkc9f4_0 : 16;
    u32 unkc9f4_16 : 3;
    u32 unkc9f4_19 : 13;
} Ov011_0226d06c;

typedef struct {
    char pad0[0x9f0];
    u32 unk9f0_0 : 8;
    u32 unk9f0_8 : 4;
    u32 unk9f0_12 : 20;
} Ov011_0227906c;

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;
extern Ov011_0227269c data_ov011_0227269c;

extern u32 func_ov011_0226ac84(void);
extern int func_ov000_021bb808(int id);
extern int func_ov011_0226251c(Ov011_0227269c *list, int message);
extern Unk_021bb7a0 *func_ov000_021bb76c(int arg0, int index);
extern int func_ov011_02262750(Entry *entry, int message);
extern int func_ov011_02262328(Entry *entry, int message);
extern int func_ov000_021bdb78(int id);

void func_ov011_02261eb0(void)
{
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    Ov011_0227269c *list = &data_ov011_0227269c;
    int state =data_ov011_0227906c.unk9f0_8;
    int kind;
    Entry *entry;
    int i;
    int first;
    int loaded;
    int busy;
    int count;
    int start;
    Unk_021bb7a0 *item;

    if (state <= 0) {
        return;
    }
    if (func_ov011_0226ac84() != 0) {
        return;
    }
    kind = work->unkc9f4_16 - 1;
    first = list->unk69e4_0 * 8;
    count = func_ov000_021bb808(kind) - first >= 40 ? 40 : func_ov000_021bb808(kind) - first;
    loaded = 0;
    busy = 0;
    start = first % 40;
    list->unk69e4_16 = 0x30;
    list->unk69e8_0 = 0x10;
    work->unkc9f0_8++;
    if (state <= 3) {
        func_ov011_0226251c(list, state);
    }
    if (state == 2) {
        for (i = 0; i < 40; i++) {
            Entry *entry =&list->unk0[(i + start) % 40];
            if (i < count) {
                item = func_ov000_021bb76c(kind, i + first);
                entry->unk29c_0 = item->unk0_19;
                entry->unkcc = entry->unk298 | ((u16)(i + first) << 16);
                entry->unk29c_4 = i % 8 * 0x18 + 0xb;
                entry->unk29c_12 = i / 8 * 0x1c + 0x10;
                if (entry->unk298 == item->unk0_0) {
                    entry->unk29c_20 = 1;
                    func_ov011_02262750(entry, 2);
                    func_ov011_02262328(entry, 2);
                } else if (func_ov000_021bdb78(item->unk0_0) != 0) {
                    entry->unk29c_20 = 1;
                    entry->unk298 = item->unk0_0;
                    func_ov011_02262750(entry, 1);
                    func_ov011_02262750(entry, -1);
                    func_ov011_02262750(entry, 2);
                    func_ov011_02262328(entry, 2);
                } else {
                    entry->unk29c_20 = 0;
                    func_ov011_02262750(entry, -2);
                    func_ov011_02262328(entry, -2);
                }
            } else {
                entry->unk29c_20 = 1;
                func_ov011_02262750(entry, -2);
                func_ov011_02262328(entry, -2);
            }
        }
    }
    if (state >= 2) {
        for (i = 0; i < count; i++) {
            entry = &list->unk0[(i + start) % 40];
            item = func_ov000_021bb76c(kind, i + first);
            if (entry->unk298 != item->unk0_0) {
                if (loaded++ < 4) {
                    entry->unk298 = item->unk0_0;
                    func_ov011_02262750(entry, 1);
                    func_ov011_02262750(entry, -1);
                    busy++;
                }
            } else if (entry->unk29c_20 == 0) {
                entry->unk29c_20 = 1;
                func_ov011_02262750(entry, 2);
                func_ov011_02262328(entry, 2);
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
