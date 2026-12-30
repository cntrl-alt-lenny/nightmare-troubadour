#include "game/memory_clear.h"

typedef unsigned short u16;

typedef struct {
    const void *commands;
    int timer;
    char pad8[0x60];
} ScriptObjectState;

typedef struct {
    char pad0[0xc];
    int tileOffset;
    short paletteOffset;
    char pad12[2];
    u16 unk14_0 : 4;
    u16 unk14_4 : 1;
} ScriptLoadOut;

typedef struct {
    int type;
    char name[0x20];
    int texture;
    int palette;
    ScriptLoadOut *out;
    void (*callback)(void *arg);
    void *arg;
    void *data;
} ScriptLoadRequest;

extern char *strcpy(char *dst, const char *src);
extern int func_0201f738(ScriptLoadRequest *request);
extern void func_020227cc(void *arg);

typedef struct {
    char pad0[0xc];
    char *texture;
    char pad10[4];
    int textureAddress;
    int paletteAddress;
    char pad1c[0xc];
    int flags;
} ScriptMesh;

typedef struct {
    ScriptObjectState state;
    ScriptMesh mesh;
    char pad94[0xd2];
    u16 unk166_0 : 7;
    u16 loading : 1;
} ScriptModel;

int func_020227e0(ScriptModel *model) {
    ScriptLoadRequest request;
    ScriptMesh *mesh = &model->mesh;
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
        request.callback = func_020227cc;
        request.arg = model;
        func_0201f738(&request);
        model->loading = 1;
    }
    return 1;
}
