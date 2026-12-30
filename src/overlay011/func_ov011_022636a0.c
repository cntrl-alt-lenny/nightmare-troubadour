typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x54];
    void *unk54;
    char pad58[0x84];
} Ov000Object;

typedef struct {
    Ov000Object unk0[25];
    char pad157c[8];
    u16 unk1584;
    char pad1586[2];
    u32 unk1588_0 : 8;
    u32 unk1588_8 : 8;
    u32 unk1588_16 : 1;
    u32 unk1588_17 : 3;
    u32 unk1588_20 : 3;
    u32 unk1588_23 : 3;
    u32 unk1588_26 : 6;
} Ov011Row;

typedef struct {
    char pad0[0xc9d8];
    int unkc9d8;
    int unkc9dc;
    int unkc9e0;
} Ov011_0226d06c;

typedef struct {
    u8 unk0;
    u8 unk1;
} Offset;

extern Ov011_0226d06c data_ov011_0226d06c;
extern Offset data_ov011_0226bb54[];

extern void func_ov000_021bb6b4(Ov000Object *obj, int value);
extern void func_ov000_021bb5d8(Ov000Object *obj, int z);
extern int func_ov011_0225f2c4(Ov000Object *model, int arg1, int index, int arg3);
extern void func_ov011_02263d24(Ov000Object *objs, int arg1, int value, int x, unsigned int y, int width, int count, int fill);
extern int func_ov011_02263ef0(int value);
extern int func_ov000_021bc7e0(int id, int card);
extern int func_02027604(int id);
extern void func_0203abf4(void *obj, int value);
extern u32 Card_GetAttribute(int id);
extern u32 Card_GetLevel(int id);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);

int func_ov011_022636a0(Ov011Row *row, int mode) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    Ov000Object *part;
    int value;
    int i;
    int x;
    int y;
    int card;
    int isSpecial;
    u32 j;

    switch (mode) {
    case 2:
        x = row->unk1588_0 + work->unkc9d8;
        y = row->unk1588_8 + work->unkc9dc;
        card = row->unk1584;
        isSpecial = 0;
        for (i = 2; i < 25; i++) {
            func_ov000_021bb6b4(&row->unk0[i], 0);
        }
        switch (Card_GetAttribute(card)) {
        case 8:
        case 9:
            isSpecial = 1;
            break;
        }
        if (!isSpecial) {
            part = &row->unk0[2];
            func_ov011_0225f2c4(part, 0, 5, 2);
            func_ov000_021bb5d8(part, work->unkc9e0);
            func_ov000_021bb6b4(part, 1);

            part = &row->unk0[3];
            func_ov011_0225f2c4(part, 0, 7, Card_GetLevel(card));
            func_ov000_021bb5d8(part, work->unkc9e0);
            func_ov000_021bb6b4(part, 1);

            part = &row->unk0[6];
            func_ov011_0225f2c4(part, 0, 5, 0);
            func_ov000_021bb5d8(part, work->unkc9e0);
            func_ov000_021bb6b4(part, 1);

            value = Card_GetAttack(card);
            func_ov011_02263d24(&row->unk0[7], 7, value, (x + data_ov011_0226bb54[10].unk0) << 12,
                                (y + data_ov011_0226bb54[10].unk1) << 12, 8, 4, 0);
            row->unk1588_17 = func_ov011_02263ef0(value);

            part = &row->unk0[11];
            func_ov011_0225f2c4(part, 0, 5, 1);
            func_ov000_021bb5d8(part, work->unkc9e0);
            func_ov000_021bb6b4(part, 1);

            value = Card_GetDefence(card);
            func_ov011_02263d24(&row->unk0[12], 7, value, (x + data_ov011_0226bb54[15].unk0) << 12,
                                (y + data_ov011_0226bb54[15].unk1) << 12, 8, 4, 0);
            row->unk1588_20 = func_ov011_02263ef0(value);

            part = &row->unk0[4];
            func_ov011_0225f2c4(part, 0, 2, Card_GetType(card) - 1);
            func_ov000_021bb5d8(part, work->unkc9e0);
            func_ov000_021bb6b4(part, 1);
        } else {
            u32 icon = Card_GetIcon(card);

            if (icon != 0) {
                part = &row->unk0[4];
                func_ov011_0225f2c4(part, 0, 1, icon - 1);
                func_ov000_021bb5d8(part, work->unkc9e0);
                func_ov000_021bb6b4(part, 1);
            }
        }

        part = &row->unk0[5];
        func_ov011_0225f2c4(part, 0, 0, Card_GetAttribute(card) - 1);
        func_ov000_021bb5d8(part, work->unkc9e0);
        func_ov000_021bb6b4(part, 1);

        value = func_ov000_021bc7e0(0, card);
        func_ov011_02263d24(&row->unk0[17], 6, value, (x + data_ov011_0226bb54[19].unk0) << 12,
                            (y + data_ov011_0226bb54[19].unk1) << 12, 4, 1, 0);
        row->unk1588_23 = func_ov011_02263ef0(value);
        part = &row->unk0[16];
        func_ov011_0225f2c4(part, 0, 8, value == 0 ? 1 : 0);
        func_ov000_021bb5d8(part, work->unkc9e0);
        func_ov000_021bb6b4(part, 1);

        value = func_ov000_021bc7e0(1, card);
        func_ov011_02263d24(&row->unk0[21], 6, value, (x + data_ov011_0226bb54[21].unk0) << 12,
                            (y + data_ov011_0226bb54[21].unk1) << 12, 4, 1, 0);
        part = &row->unk0[20];
        func_ov011_0225f2c4(part, 0, 8, (value == 0 ? 1 : 0) + 2);
        func_ov000_021bb5d8(part, work->unkc9e0);
        func_ov000_021bb6b4(part, 1);

        value = func_ov000_021bc7e0(2, card);
        func_ov011_02263d24(&row->unk0[23], 6, value, (x + data_ov011_0226bb54[23].unk0) << 12,
                            (y + data_ov011_0226bb54[23].unk1) << 12, 4, 1, 0);
        part = &row->unk0[22];
        func_ov011_0225f2c4(part, 0, 8, (value == 0 ? 1 : 0) + 4);
        func_ov000_021bb5d8(part, work->unkc9e0);
        func_ov000_021bb6b4(part, 1);

        part = &row->unk0[24];
        value = func_02027604(card);
        if (value < 3) {
            func_ov011_0225f2c4(part, 0, 0x36, value);
            func_ov000_021bb5d8(part, work->unkc9e0 - 1);
            func_ov000_021bb6b4(part, 1);
        }

        for (j = 0; j < 25; j++) {
            func_0203abf4(row->unk0[j].unk54, 0x7fff);
        }
        return 1;
    default:
        return 1;
    case 1:
        return 0;
    }
}
