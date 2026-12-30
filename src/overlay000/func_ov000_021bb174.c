#include "game/memory_clear.h"

typedef struct Ov000Texture Ov000Texture;
typedef struct {
    char pad0[0xd0];
    unsigned unkD0_0 : 8;
    unsigned unkD0_8 : 8;
    unsigned unkD0_16 : 2;
    unsigned unkD0_18 : 1;
    char padD4[8];
} Ov000Object;
typedef struct Sprite Sprite;
typedef struct {
    short unk0, unk2;
    int unk4, unk8, unkC, unk10;
} Rect;
typedef Rect Ov000TextureArea;
typedef struct {
    Sprite *unk0;
    Ov000Object unk4;
    unsigned char unkE0;
} Owner;

extern void func_ov000_021bb318(Ov000Object *obj, Ov000Texture *texture);
extern void func_ov000_021bad70(Sprite *sprite, int index, Rect *rect);
extern void func_ov000_021bb5e4(Ov000Object *obj, Ov000TextureArea *src);

void func_ov000_021bb174(Owner *owner, Ov000Texture *texture, Sprite *sprite, int index) {
    Ov000Object *obj = &owner->unk4;
    Rect rect;

    MI_CpuClear32(owner, sizeof(*owner));
    func_ov000_021bb318(obj, texture);
    func_ov000_021bad70(sprite, index, &rect);
    func_ov000_021bb5e4(obj, &rect);
    owner->unkE0 = index;
    owner->unk0 = sprite;
}
