#include "../game/ov015_entry.h"
#include "../game/ov015_shared.h"
#include "../game/angle_tables.h"

extern int rand(void);
extern void func_ov015_0227b158(Ov015Entry *obj, Ov015_02264150 *src);

void func_ov015_02277388(Ov015Entry *obj) {
    Ov015_02264150 pos;
    int angle = rand() * 0x8000 / 0x8000 + 0x8000;
    int sin = gSinCosTable[(angle >> 4) * 2];
    int cos = gSinCosTable[(angle >> 4) * 2 + 1];
    u32 radius = 0x2d1;
    int y = obj->unk8 + sin * radius;
    int x = obj->unk4 + cos * radius;

    pos.unk0 = x;
    pos.unk4 = y;
    pos.unk8 = 0;
    func_ov015_0227b158(obj, &pos);
}
