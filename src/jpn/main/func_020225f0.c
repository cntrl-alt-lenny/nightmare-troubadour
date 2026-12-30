#include "../game/script_load_request.h"
#include "../game/script_objects.h"
#include <nitro/mi.h>

typedef unsigned short u16;

extern char *strcpy(char *dst, const char *src);
extern int func_0201f548(ScriptLoadRequest *request);
extern void func_020225dc(void *arg);

int func_020225f0(ScriptModel *model) {
    ScriptLoadRequest request;
    ScriptMeshData *mesh = &model->mesh;
    int address;
    int keep;

    if (mesh->texture) {
        MI_CpuClear32(&request, sizeof(request));
        request.type = 0;
        strcpy(request.name, mesh->texture);
        address = mesh->textureAddress;
        keep = 1;
        if (address >= 0 && !(mesh->flags & 1)) {
            keep = 0;
        }
        if (keep) {
            address = -1;
        }
        request.texture = address;
        address = mesh->paletteAddress;
        keep = 1;
        if (address >= 0 && !(mesh->flags & 2)) {
            keep = 0;
        }
        if (keep) {
            address = -1;
        }
        request.palette = address;
        request.callback = func_020225dc;
        request.arg = model;
        func_0201f548(&request);
        model->loading = 1;
    }
    return 1;
}
