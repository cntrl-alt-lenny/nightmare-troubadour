#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Unk02263ca4 Unk02263ca4;
typedef struct {
    int x, y, z;
} Vec;

struct Unk02263ca4 {
    void (*unk0)(Unk02263ca4 *obj, Vec *src, int hidden);
    int unk4;
    int unk8;
    u8 padC[0xc];
    u32 unk18_0 : 1;
    u32 unk18_1 : 2;
    u32 unk18_3 : 8;
    u32 unk18_11 : 8;
    u32 unk18_19 : 13;
    u32 unk1C_0 : 12;
    u32 unk1C_12 : 1;
    u32 unk1C_13 : 8;
    u32 unk1C_21 : 1;
    u32 unk1C_22 : 1;
    u32 unk1C_23 : 8;
    u32 unk1C_31 : 1;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
};

extern int data_ov015_0226a4a4;
extern void func_ov015_02264174(Unk02263ca4 *obj, Vec *src, int hidden);
extern void func_ov015_02263de8(Unk02263ca4 *obj, Vec *src, int hidden);

void func_ov015_02263ca4(Unk02263ca4 *obj, int kind, int x, int y, int width, int height) {
    void (*draw)(Unk02263ca4 *, Vec *, int);
    int active;

    MI_CpuClear32(obj, sizeof(*obj));
    obj->unk4 = x;
    obj->unk8 = y;
    obj->unk18_3 = width;
    obj->unk18_11 = (u8)height;
    obj->unk21 = kind;
    obj->unk18_0 = 0;
    obj->unk23 = data_ov015_0226a4a4++;
    draw = func_ov015_02264174;
    active = 0;
    switch (kind) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        active = 1;
        break;
    case 0:
    case 5:
        draw = func_ov015_02263de8;
        break;
    }
    obj->unk1C_21 = active;
    obj->unk0 = draw;
    obj->unk1C_23 = 0xff;
}
