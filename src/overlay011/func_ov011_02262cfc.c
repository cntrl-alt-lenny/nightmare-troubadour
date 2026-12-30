typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int unk0;
    u32 unk4_0 : 1;
    u32 unk4_1 : 2;
    u32 unk4_3 : 29;
    char pad8[0xd4];
} Ov000Unk;

typedef struct {
    Ov000Unk unk0[25];
    char pad157c[8];
    u16 unk1584;
    char pad1586[2];
    u32 unk1588_0 : 17;
    u32 unk1588_17 : 3;
    u32 unk1588_20 : 3;
    u32 unk1588_23 : 3;
    u32 unk1588_26 : 6;
} Ov011Row;

extern u32 Card_GetIcon(int id);
extern int func_02027604(int id);
extern u32 Card_GetAttribute(int id);
/* Its own source declares no parameters, but it hands r0 and r1 on to
   func_ov000_021ba2b4(Ov000Unk *, unsigned int). */
extern void func_ov000_021bb6b4(Ov000Unk *obj, u32 value);
extern void func_ov000_021bb68c(Ov000Unk *self, u32 value);

void func_ov011_02262cfc(Ov011Row *row, u32 value) {
    int id = row->unk1584;
    int i;
    int isSpecial = 0;
    u32 icon;
    int j;
    int kind;

    icon = Card_GetIcon(id);
    kind = func_02027604(id);
    switch (Card_GetAttribute(id)) {
    case 8:
    case 9:
        isSpecial = 1;
        break;
    }

    if (value != 0) {
        for (i = 0; i < 25; i++) {
            if (i == 24 && kind == 3) {
                continue;
            }
            if (isSpecial) {
                switch (i) {
                case 2:
                case 3:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    break;
                case 17:
                    for (j = 0; j < row->unk1588_23; j++) {
                        func_ov000_021bb6b4(&row->unk0[i + j], value);
                    }
                    i += 2;
                    break;
                case 4:
                    if (icon == 0) {
                        break;
                    }
                    /* fall through */
                default:
                    func_ov000_021bb6b4(&row->unk0[i], value);
                    break;
                }
            } else {
                switch (i) {
                case 7:
                    for (j = 0; j < row->unk1588_17; j++) {
                        func_ov000_021bb6b4(&row->unk0[i + j], value);
                    }
                    i += 3;
                    break;
                case 12:
                    for (j = 0; j < row->unk1588_20; j++) {
                        func_ov000_021bb6b4(&row->unk0[i + j], value);
                    }
                    i += 3;
                    break;
                case 17:
                    for (j = 0; j < row->unk1588_23; j++) {
                        func_ov000_021bb6b4(&row->unk0[i + j], value);
                    }
                    i += 2;
                    break;
                default:
                    func_ov000_021bb6b4(&row->unk0[i], value);
                    break;
                }
            }
            func_ov000_021bb68c(&row->unk0[i], value);
        }
    } else {
        int k;

        for (k = 0; k < 25; k++) {
            func_ov000_021bb6b4(&row->unk0[k], value);
            func_ov000_021bb68c(&row->unk0[k], value);
        }
    }
}
