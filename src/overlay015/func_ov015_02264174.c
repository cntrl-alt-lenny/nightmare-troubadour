typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int x, y, z;
} Vec;

typedef struct {
    u8 pad0[0x21];
    u8 unk21;
} Unk02263ca4;

typedef struct {
    u8 pad0[0x1494];
    u32 unk1494_0 : 5;
} Ov015Work;

typedef struct {
    int unk0;
    u32 unk4_0 : 3;
} Struct_02096fa8;

extern const Vec data_ov015_02269cf4;
extern Ov015Work data_ov015_0226a4a8;
extern Struct_02096fa8 data_02096fa8;
extern void MTX_Identity33_(int *);
extern void func_ov015_022642d8(int index, Vec *scale, Vec *pos, int *rotation);
extern void func_ov015_022648d4(int x, int y, int width, int height, Vec *out, int noMargin);

void func_ov015_02264174(Unk02263ca4 *obj, Vec *src, int hidden) {
    Vec pos;
    Vec scale = data_ov015_02269cf4;
    int rotation[9];
    Ov015Work *work;
    int index;
    int kind = obj->unk21;

    work = &data_ov015_0226a4a8;

    MTX_Identity33_(rotation);
    func_ov015_022648d4(src->x >> 12, src->y >> 12, 0x200, 0x200, &pos, 0);
    pos.y = src->z;
    switch (kind) {
    case 1:
        index = 6;
        break;
    case 2:
        if (data_02096fa8.unk4_0 <= 1) {
            index = 4;
        } else {
            index = 5;
        }
        break;
    case 3:
        if (work->unk1494_0 == 0) {
            index = 0x10;
        } else {
            index = 0x11;
        }
        break;
    case 6:
        index = 0xa;
        break;
    case 7:
        index = 0xb;
        break;
    case 8:
        index = 0xc;
        break;
    case 9:
        index = 0xd;
        break;
    case 10:
        index = 0xe;
        break;
    case 11:
        index = 0xf;
        break;
    case 12:
        index = 0xf;
        break;
    case 0:
    case 4:
    case 5:
        index = 3;
        break;
    }
    if (hidden) {
        return;
    }
    func_ov015_022642d8(index, &scale, &pos, rotation);
}
