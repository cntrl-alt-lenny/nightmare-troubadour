#include "game/memory_clear.h"
#include "game/script_objects.h"

extern int func_02025240(ScriptSprite *sprite);

int func_0202542c(ScriptSprite *sprite, ScriptSpriteData *data) {
    GraphicsLoadRequest *load;
    ScriptObjectState save = sprite->state;
    short screen = sprite->screen;

    MI_CpuClear32(sprite, sizeof(*sprite));
    sprite->state = save;
    sprite->screen = screen;
    sprite->still.data = *data;
    sprite->pos = data->pos;
    sprite->isStill = 1;
    sprite->visible = 1;
    sprite->active = 1;
    sprite->motion.slot = -1;
    sprite->motion.flags &= ~1;
    if (sprite->screen == 0) {
        volatile u32 *r = (volatile u32 *)0x04000000;
        u32 planes = (*r & 0x1f00) >> 8;

        *r = (*r & ~0x1f00) | ((planes | 0x10) << 8);
    } else {
        volatile u32 *r = (volatile u32 *)0x04001000;
        u32 planes = (*r & 0x1f00) >> 8;

        *r = (*r & ~0x1f00) | ((planes | 0x10) << 8);
    }
    load = &sprite->still.load;
    func_0201bafc(load);
    load->layer = (u16)(sprite->screen == 0 ? 4 : 9);
    load->tileOffset = (data->flags & 4) ? -1 : data->pictureOffset;
    load->paletteOffset = (data->flags & 8) ? -1 : (short)data->paletteOffset;
    load->useExtendedPalette = (u16)(data->colourMode == 1 ? 1 : 0);
    func_02025240(sprite);
    return 1;
}
