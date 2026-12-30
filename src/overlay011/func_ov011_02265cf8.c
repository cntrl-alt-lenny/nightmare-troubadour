typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct AnimationBank AnimationBank;
typedef struct CellBank CellBank;
typedef struct CellAnimation CellAnimation;
typedef struct Ov000Texture Ov000Texture;

typedef struct {
    u8 pad0[0xdc];
} Ov000Object;

typedef struct {
    AnimationBank *unk0;
    CellBank *unk4;
    CellAnimation **unk8;
    int unkC;
    int unk10;
    u8 pad14[4];
} Object;

typedef struct {
    int unk0;
    Ov000Object unk4;
    int unke0;
} Entry;

typedef struct {
    u32 unk0_0 : 3;
    u32 unk0_3 : 4;
    u32 unk0_7 : 9;
    u32 unk0_16 : 9;
    u32 unk0_25 : 7;
    u8 pad4[2];
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 pad9[0xb];
} Work;

typedef struct {
    Ov000Object unk0;
    u8 paddc[0x2c];
    Ov000Object unk108[4];
    Ov000Object unk478[10];
    Ov000Object unkd10[4];
    Ov000Object unk1080[2];
    Ov000Object unk1238[7];
    Ov000Object unk183c;
    Work unk1918[4];
    Object unk1968;
    Ov000Texture *unk1980;
    Entry unk1984[3];
    int unk1c30;
} Ov011_02279a78;

typedef struct {
    u8 pad0[0xc30];
    int unkc30;
} UnkStruct_0227aa78;

typedef struct {
    u8 pad0[0xd40];
    int unkd40;
} Ov011Work;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position unk0[2];
} Positions;

typedef struct {
    u16 x;
    u16 y;
} Point;

typedef struct {
    u8 unk0;
    u8 unk1;
} Frames;

extern const Positions data_ov011_0226bf64;
extern const Positions data_ov011_0226bf54;
extern const Positions data_ov011_0226bf44;
extern UnkStruct_0227aa78 data_ov011_0227aa78;
extern Ov000Object data_ov011_0227aaf8[2];
extern Ov011_02279a78 data_ov011_02279a78;
extern Ov011Work data_ov011_0226c2e4;
extern const Point data_ov011_0226bbb0[4];
extern const Point data_ov011_0226bb90[4];
extern const Point data_ov011_0226bba0[4];
extern const Frames data_ov011_0226bb88[4];
extern const char data_ov011_0226bf74[];
extern const char data_ov011_0226bf90[];
extern const char data_ov011_0226bfac[];

extern Ov000Texture *func_ov011_0225f638(void);
extern void func_ov000_021bb318(Ov000Object *obj, Ov000Texture *texture);
extern void func_ov000_021bb628(Ov000Object *model, int x, int y, int width, int height);
extern void func_ov000_021bb5c0(Ov000Object *obj, int x, int y);
extern void func_ov000_021bb654(Ov000Object *self, int x, int y);
extern void func_ov000_021bb5d8(Ov000Object *obj, int z);
extern void func_ov000_021bb6b4(Ov000Object *obj, int value);
extern void func_ov000_021bb6cc(Ov000Object *self, u32 value);
extern int func_ov011_0225f2c4(Ov000Object *model, int arg1, int index, int arg3);
extern void func_ov000_021b6678(Work *work, int x, int y, int width, int height);
extern void func_ov000_021b6664(Work *work, int (*callback)(Work *work));
extern void func_ov000_021b666c(Work *work, int arg1, int arg2);
extern void func_ov000_021baf94(Object *obj);
extern void func_ov000_021bb00c(Object *obj, const char *arg1, const char *arg2);
extern void func_ov000_021bafcc(Object *obj, int index, int active);
extern void *func_02006d98(const char *path, int mode);
extern Ov000Texture *func_ov000_021b9650(int unk0, void *file);
extern int func_ov000_021b91b4(Ov000Texture *texture);
extern void func_ov000_021bb174(Entry *entry, Ov000Texture *texture, Object *obj, int index);
extern int func_ov011_02266150(Work *work);

void func_ov011_02265cf8(void) {
    Positions sizes = data_ov011_0226bf64;
    Positions origins = data_ov011_0226bf54;
    Positions places = data_ov011_0226bf44;
    Ov011_02279a78 *data = &data_ov011_02279a78;
    Ov000Texture *texture;
    Ov000Object *obj;
    u32 i;
    Position *size;
    Position *origin;
    Position *place;

    data_ov011_0227aa78.unkc30 = 0x67;
    obj = data_ov011_0227aaf8;
    texture = func_ov011_0225f638();
    size = sizes.unk0;
    origin = origins.unk0;
    place = places.unk0;
    for (i = 0; i < 2; obj++, size++, origin++, place++, i++) {
        func_ov000_021bb318(obj, texture);
        func_ov000_021bb628(obj, origin->x, origin->y, size->x, size->y);
        func_ov000_021bb5c0(obj, size->x, size->y);
        func_ov000_021bb654(obj, place->x, place->y);
        func_ov000_021bb5d8(obj, data->unk1c30 + 1);
        func_ov000_021bb6b4(obj, 1);
        func_ov000_021bb6cc(obj, 1);
    }

    func_ov000_021bb318(&data->unk0, 0);
    func_ov000_021bb628(&data->unk0, 0, 0, 0x80000, 0xe000);
    func_ov000_021bb5c0(&data->unk0, 0x80000, 0xe000);
    func_ov000_021bb6cc(&data->unk0, 1);

    {
        Ov000Object *obj = data->unk108;
        u32 i;

        for (i = 0; i < 4; i++, obj++) {
            func_ov000_021bb318(obj, 0);
            func_ov000_021bb6cc(obj, 1);
        }
    }
    {
        Ov000Object *obj = data->unk478;
        u32 i;

        for (i = 0; i < 10; i++, obj++) {
            func_ov000_021bb318(obj, 0);
            func_ov000_021bb6cc(obj, 1);
        }
    }
    {
        Ov000Object *obj = data->unkd10;
        u32 i;

        for (i = 0; i < 4; i++, obj++) {
            func_ov000_021bb318(obj, 0);
            func_ov000_021bb6cc(obj, 1);
        }
    }
    {
        Ov000Object *obj = data->unk1238;
        u32 i;

        for (i = 0; i < 7; i++, obj++) {
            func_ov000_021bb318(obj, 0);
            func_ov000_021bb5d8(obj, 0x66);
            func_ov000_021bb6cc(obj, 1);
        }
    }
    {
        Ov000Object *obj = &data->unk183c;

        func_ov000_021bb318(obj, 0);
        func_ov000_021bb5d8(obj, 0x66);
        func_ov011_0225f2c4(obj, 0, 0x13, 0);
        func_ov000_021bb654(obj, 0xe4000, 0xa4000);
    }
    {
        Object *cells;
        u32 k;
        Work *work;
        const Point *areas = data_ov011_0226bbb0;
        const Point *points = data_ov011_0226c2e4.unkd40 == 0 ? data_ov011_0226bb90 : data_ov011_0226bba0;

        work = data->unk1918;
        for (k = 0; k < 4; k++, work++) {
            func_ov000_021b6678(work, points[k].x, points[k].y, areas[k].x, areas[k].y);
            func_ov000_021b6664(work, func_ov011_02266150);
            func_ov000_021b666c(work, data_ov011_0226bb88[k].unk0, data_ov011_0226bb88[k].unk1);
            work->unk8 = k;
        }

        cells = &data->unk1968;
        func_ov000_021baf94(cells);
        func_ov000_021bb00c(cells, data_ov011_0226bf74, data_ov011_0226bf90);
        {
            int i;

            for (i = 0; i < 5; i++) {
                func_ov000_021bafcc(cells, i, 0);
            }
        }
        {
            Ov000Texture *texture = func_ov000_021b9650(0, func_02006d98(data_ov011_0226bfac, 4));
            Entry *entry;
            u32 i;

            func_ov000_021b91b4(texture);
            data->unk1980 = texture;
            entry = data->unk1984;
            for (i = 0; i < 3; i++, entry++) {
                func_ov000_021bb174(entry, texture, cells, data_ov011_0226bb88[i].unk0);
                func_ov000_021bb654(&entry->unk4, (points[i].x - 1) << 12, points[i].y << 12);
                func_ov000_021bb5d8(&entry->unk4, 0x65);
            }
        }
    }
}
