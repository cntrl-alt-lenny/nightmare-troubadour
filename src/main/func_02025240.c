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
extern void func_0202522c(void *arg);

typedef struct {
    char *file;
    char pad4[0x1c];
} ScriptSpriteData;

typedef struct {
    ScriptObjectState state;
    ScriptSpriteData data;
    ScriptLoadOut load;
    char padA0[0x12a];
    u16 unk1ca_0 : 3;
    u16 loading : 1;
} ScriptSprite;

int func_02025240(ScriptSprite *sprite) {
    ScriptLoadRequest request;
    ScriptSpriteData *data = &sprite->data;
    ScriptLoadOut *load = &sprite->load;

    if (sprite->data.file != 0) {
        MI_CpuClear32(&request, sizeof(request));
        request.type = 2;
        strcpy(request.name, data->file);
        request.out = load;
        request.texture = load->tileOffset;
        request.palette = load->paletteOffset;
        request.callback = func_0202522c;
        request.arg = sprite;
        func_0201f738(&request);
        sprite->loading = 1;
    }
    return 1;
}
