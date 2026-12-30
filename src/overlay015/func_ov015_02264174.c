#include "game/main_shared.h"
#include "game/ov015_shared.h"
#include "nitro/vec.h"

typedef struct {
    u8 pad0[0x21];
    u8 unk21;
} Unk02263ca4;

extern const Vec3 data_ov015_02269cf4;
extern Ov015Work data_ov015_0226a4a8;
extern Main_02096fa8 data_02096fa8;
struct MtxFx33;
extern void MTX_Identity33_(struct MtxFx33 *mtx);
extern void func_ov015_022642d8(int index, Vec3 *scale, Vec3 *pos, const struct MtxFx33 *rotation);
extern void func_ov015_022648d4(int x, int y, int width, int height, Vec3 *out, int noMargin);

void func_ov015_02264174(Unk02263ca4 *obj, Vec3 *src, int hidden) {
    Vec3 pos;
    Vec3 scale = data_ov015_02269cf4;
    int rotation[9];
    Ov015Work *work;
    int index;
    int kind = obj->unk21;

    work = &data_ov015_0226a4a8;

    MTX_Identity33_((struct MtxFx33 *)rotation);
    func_ov015_022648d4(src->x >> 12, src->y >> 12, 0x200, 0x200, &pos, 0);
    pos.y = src->z;
    switch (kind) {
    case 1:
        index = 6;
        break;
    case 2:
        if (data_02096fa8.language <= 1) {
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
    func_ov015_022642d8(index, &scale, &pos, (struct MtxFx33 *)rotation);
}
