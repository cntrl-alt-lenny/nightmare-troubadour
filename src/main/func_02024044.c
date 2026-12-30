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
extern void func_02024034(void *arg);

typedef struct {
    char *file;
    char pad4[0x1c];
} ScriptBackgroundData;

typedef struct {
    ScriptObjectState state;
    ScriptBackgroundData data;
    ScriptLoadOut load;
    char padA0[0x2e];
    u16 unkce_0 : 3;
    u16 loading : 1;
} ScriptBackground;

int func_02024044(ScriptBackground *background) {
    ScriptLoadRequest request;
    ScriptBackgroundData *data = &background->data;
    ScriptLoadOut *load = &background->load;

    if (background->data.file) {
        MI_CpuClear32(&request, sizeof(request));
        request.type = 1;
        strcpy(request.name, data->file);
        request.out = load;
        request.texture = load->tileOffset;
        request.palette = load->paletteOffset;
        request.callback = func_02024034;
        request.arg = background;
        func_0201f738(&request);
        background->loading = 1;
    }
    return 1;
}
