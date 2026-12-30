typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Sprite {
    u16 attr0;
    u16 attr1;
    u16 attr2;
    u16 affine;
} Sprite;

typedef struct SpriteEntry {
    Sprite sprite;
    short next;
    short unka;
} SpriteEntry;

typedef struct SpriteQueue {
    Sprite output[0x80];
    SpriteEntry entries[0x80];
    short count;
    short first[0x20];
    int engine;
    void (*send)(const void *src, u32 offset, u32 size);
} SpriteQueue;

typedef union FillValue {
    s16 s;
    u16 u;
} FillValue;

extern SpriteQueue *data_02093e24;
extern SpriteQueue *data_02093e28;

extern void MIi_CpuClear16(unsigned short value, void *dst, int size);
extern void SpriteList_Clear(int engine);
extern void GXS_LoadOAM(const void *src, unsigned int offset, unsigned int size);
extern void GX_LoadOAM(const void *src, unsigned int offset, unsigned int size);

void func_020063b0(int engine) {
    SpriteQueue *queue;
    FillValue fill;

    switch (engine) {
    case 1:
        queue = data_02093e24;
        break;
    case 2:
        queue = data_02093e28;
        break;
    default:
        queue = 0;
        break;
    }
    fill.s = 0;
    MIi_CpuClear16(fill.u, queue, sizeof(*queue));
    SpriteList_Clear(engine);
    queue->engine = engine;
    switch (engine) {
    case 1:
        queue->send = GX_LoadOAM;
        return;
    case 2:
        queue->send = GXS_LoadOAM;
        return;
    }
}
