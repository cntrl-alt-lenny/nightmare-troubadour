#include "../game/script_load_request.h"
#include "../game/script_objects.h"
#include <nitro/mi.h>

typedef unsigned short u16;

extern char *strcpy(char *dst, const char *src);
extern int func_0201f548(ScriptLoadRequest *request);
extern void func_02023e44(void *arg);

int func_02023e54(ScriptBackground *background) {
    ScriptLoadRequest request;
    ScriptBackgroundData *data = &background->data;
    GraphicsLoadRequest *load = &background->load;

    if (background->data.file) {
        MI_CpuClear32(&request, sizeof(request));
        request.type = 1;
        strcpy(request.name, data->file);
        request.out = load;
        request.texture = load->tileOffset;
        request.palette = load->paletteOffset;
        request.callback = func_02023e44;
        request.arg = background;
        func_0201f548(&request);
        background->loading = 1;
    }
    return 1;
}
