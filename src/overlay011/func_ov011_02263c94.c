typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xd0];
    u32 unkD0 : 8;
    u32 unkD1 : 8;
    u32 unkD2_0 : 1;
    u32 unkD2_1 : 1;
    u32 unkD2_2 : 1;
    u32 unkD2_3 : 1;
    u8 padD4[8];
} UnkStruct;

typedef struct {
    UnkStruct unk0[25];
    u8 pad157c[0xc];
    u8 unk1588;
    u8 unk1589;
} Obj;

typedef struct {
    u8 pad0[0x9d8];
    int unk9d8;
    int unk9dc;
} Ov011_0227906c;

typedef struct {
    u8 unk0;
    u8 unk1;
} Offset;

extern Ov011_0227906c data_ov011_0227906c;
extern Offset data_ov011_0226bb54[];
/* Empty list: the known definition names only self, but r1 and r2 are set here too. */
extern void func_ov000_021bb654(UnkStruct *self, int x, int y);

void func_ov011_02263c94(Obj *obj, int all)
{
    UnkStruct *part = obj->unk0;
    int i;
    int x = obj->unk1588 + data_ov011_0227906c.unk9d8;
    int y = obj->unk1589 + data_ov011_0227906c.unk9dc;
    Offset *offset = data_ov011_0226bb54;

    for (i = 0; i < 25; i++, offset++, part++) {
        if (all == 0 || i != 0) {
            func_ov000_021bb654(part,(x + offset->unk0) << 12,
                                (y + offset->unk1) << 12);
        }
    }
}
