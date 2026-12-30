typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} CellOam;

typedef struct {
    int unk0;
    CellOam *unk4;
} Cell;

typedef struct {
    char pad0[0x2c];
    Cell *unk2c;
} Animation;

typedef struct {
    char pad0[8];
    Animation **unk8;
} Sprite;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    int unk10;
} Rect;

typedef union {
    struct {
        u16 attr0;
        u16 attr1;
        u16 attr2;
        u16 attr3;
    } h;
    u32 attr01;
    struct {
        u32 y : 8;
        u32 rsMode : 2;
        u32 objMode : 2;
        u32 mosaic : 1;
        u32 colorMode : 1;
        u32 shape : 2;
        u32 x : 9;
        u32 rsParam : 5;
        u32 size : 2;
        u32 charNo : 10;
        u32 priority : 2;
        u32 palette : 4;
        u32 unk6 : 16;
    } b;
} OamAttr;

void func_ov000_021bad70(Sprite *sprite, int index, Rect *rect)
{
    OamAttr attr;
    int width;
    int height;
    u32 colorMode;
    u32 charNo;
    CellOam *oam;

    oam = sprite->unk8[index]->unk2c->unk4;
    attr.h.attr0 = oam->unk0;
    attr.h.attr1 = oam->unk2;
    attr.h.attr2 = oam->unk4;
    colorMode = attr.b.colorMode;

    switch ((int)(attr.attr01 & 0xc000c000)) {
    case 0:
        width = 8;
        height = 8;
        break;
    case 0x40000000:
        width = 0x10;
        height = 0x10;
        break;
    case 0x80000000:
        width = 0x20;
        height = 0x20;
        break;
    case 0xc0000000:
        width = 0x40;
        height = 0x40;
        break;
    case 0x4000:
        width = 0x10;
        height = 8;
        break;
    case 0x40004000:
        width = 0x20;
        height = 8;
        break;
    case 0x80004000:
        width = 0x20;
        height = 0x10;
        break;
    case 0xc0004000:
        width = 0x40;
        height = 0x20;
        break;
    case 0x8000:
        width = 8;
        height = 0x10;
        break;
    case 0x40008000:
        width = 8;
        height = 0x20;
        break;
    case 0x80008000:
        width = 0x10;
        height = 0x20;
        break;
    case 0xc0008000:
        width = 0x20;
        height = 0x40;
        break;
    }
    rect->unkc = width << 12;
    rect->unk10 = height << 12;

    switch (colorMode) {
    case 0:
        charNo = attr.b.charNo;
        rect->unk4 = (charNo & 0x1f) << 15;
        rect->unk8 = (charNo & 0x3e0) << 10;
        return;
    case 1:
        charNo = attr.b.charNo;
        rect->unk4 = (charNo & 0x1f) << 14;
        rect->unk8 = (charNo & 0x3e0) << 10;
        return;
    }
}
