#include "game/memory_clear.h"
#include "game/ov000_object.h"

typedef struct Sprite Sprite;

typedef struct {
    Sprite *unk0;
    Ov000Object unk4;
    unsigned char unkE0;
} Owner;

extern void func_ov000_021bb318(Ov000Object *obj, Ov000Texture *texture);
extern void func_ov000_021bad70(Sprite *sprite, int index, Ov000TextureArea *rect);
extern void func_ov000_021bb5e4(Ov000Object *obj, Ov000TextureArea *src);

void func_ov000_021bb174(Owner *owner, Ov000Texture *texture, Sprite *sprite, int index) {
    Ov000Object *obj = &owner->unk4;
    Ov000TextureArea rect;

    MI_CpuClear32(owner, sizeof(*owner));
    func_ov000_021bb318(obj, texture);
    func_ov000_021bad70(sprite, index, &rect);
    func_ov000_021bb5e4(obj, &rect);
    owner->unkE0 = index;
    owner->unk0 = sprite;
}
