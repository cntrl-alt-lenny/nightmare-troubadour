#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    void *unk0;
    char pad4[0x64];
} ScriptObjectState;

typedef struct {
    int x, y, z;
} ScriptVec;

typedef struct {
    void *unk0;
    u8 colourMode;
    int pictureOffset;
    int paletteOffset;
    ScriptVec pos;
    int flags;
} ScriptSpriteData;

typedef struct {
    char pad0[0xc];
    int tileOffset;
    short paletteOffset;
    u16 unk12;
    u16 layer : 4;
    u16 useExtendedPalette : 1;
    char pad16[0xe];
} GraphicsLoad;

typedef struct {
    ScriptObjectState state;
    ScriptSpriteData data;
    GraphicsLoad load;
    char padac[0xfc];
    ScriptVec pos;
    char pad1b4[0xc];
    short unk1c0;
    char pad1c2;
    u8 unk1c3;
    short screen;
    char pad1c6[4];
    u16 unk1ca_0 : 1;
    u16 unk1ca_1 : 1;
    u16 unk1ca_2 : 1;
} ScriptSprite;

extern int func_0201bafc(void *dest);
extern int func_02025240(void *sprite);

int func_0202542c(ScriptSprite *sprite, ScriptSpriteData *data) {
    GraphicsLoad *load;
    ScriptObjectState save = sprite->state;
    short screen = sprite->screen;

    MI_CpuClear32(sprite, sizeof(*sprite));
    sprite->state = save;
    sprite->screen = screen;
    sprite->data = *data;
    sprite->pos = data->pos;
    sprite->unk1ca_2 = 1;
    sprite->unk1ca_1 = 1;
    sprite->unk1ca_0 = 1;
    sprite->unk1c0 = -1;
    sprite->unk1c3 &= ~1;
    if (sprite->screen == 0) {
        volatile u32 *r = (volatile u32 *)0x04000000;
        u32 planes = (*r & 0x1f00) >> 8;

        *r = (*r & ~0x1f00) | ((planes | 0x10) << 8);
    } else {
        volatile u32 *r = (volatile u32 *)0x04001000;
        u32 planes = (*r & 0x1f00) >> 8;

        *r = (*r & ~0x1f00) | ((planes | 0x10) << 8);
    }
    load = &sprite->load;
    func_0201bafc(load);
    load->layer = (u16)(sprite->screen == 0 ? 4 : 9);
    load->tileOffset = (data->flags & 4) ? -1 : data->pictureOffset;
    load->paletteOffset = (data->flags & 8) ? -1 : (short)data->paletteOffset;
    load->useExtendedPalette = (u16)(data->colourMode == 1 ? 1 : 0);
    func_02025240(sprite);
    return 1;
}
