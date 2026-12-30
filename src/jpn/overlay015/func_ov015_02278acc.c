#include <nitro/mi.h>
#include "../game/ov015_entry.h"

extern int data_ov015_0227f104;
extern void func_ov015_02278fc4(Ov015Entry *obj, Vec3 *src, int hidden);
extern void func_ov015_02278c10(Ov015Entry *obj, Vec3 *src, int hidden);

void func_ov015_02278acc(Ov015Entry *obj, int kind, int x, int y, int width, int height) {
    void (*draw)(Ov015Entry *, Vec3 *, int);
    int active;

    MI_CpuClear32(obj, sizeof(*obj));
    obj->unk4 = x;
    obj->unk8 = y;
    obj->unk18_3 = width;
    obj->unk18_11 = (u8)height;
    obj->unk21 = kind;
    obj->unk18_0 = 0;
    obj->unk23 = data_ov015_0227f104++;
    draw = func_ov015_02278fc4;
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
        draw = func_ov015_02278c10;
        break;
    }
    obj->unk1C_21 = active;
    obj->draw = draw;
    obj->unk1C_23 = 0xff;
}
