#include <nitro/mi.h>
#include "../game/script_objects.h"

extern char *strcpy(char *dst, const char *src);
extern int func_0201f590(ScriptLoadRequest *request);
extern void func_02025084(void *arg);

int func_02025098(ScriptSprite *sprite) {
    ScriptLoadRequest request;
    ScriptSpriteData *data = &sprite->still.data;
    GraphicsLoadRequest *load = &sprite->still.load;

    if (sprite->still.data.file != 0) {
        MI_CpuClear32(&request, sizeof(request));
        request.type = 2;
        strcpy(request.name, data->file);
        request.out = load;
        request.texture = load->tileOffset;
        request.palette = load->paletteOffset;
        request.callback = func_02025084;
        request.arg = sprite;
        func_0201f590(&request);
        sprite->loading = 1;
    }
    return 1;
}
