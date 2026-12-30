#include "../game/ov000_shared.h"
#include <nitro/mi.h>
#include "../game/ov000_object.h"

extern void func_ov000_021b916c(Ov000Object *obj, Ov000Texture *texture);
extern void func_ov000_021b8bc4(Ov000_021bafcc *sprite, int index, Ov000TextureArea *rect);
extern void func_ov000_021b9438(Ov000Object *obj, Ov000TextureArea *src);

void func_ov000_021b8fc8(Ov000_021bb0d0 *owner, Ov000Texture *texture, Ov000_021bafcc *sprite, int index) {
    Ov000Object *obj = &owner->unk4;
    Ov000TextureArea rect;

    MI_CpuClear32(owner, sizeof(*owner));
    func_ov000_021b916c(obj, texture);
    func_ov000_021b8bc4(sprite, index, &rect);
    func_ov000_021b9438(obj, &rect);
    owner->unkE0_0 = index;
    owner->unk0 = sprite;
}
