typedef unsigned short u16;

typedef struct {
    u16 attr0;
    u16 attr1;
    u16 attr2;
    u16 affine;
} Sprite;

typedef struct {
    Sprite sprite;
    short next;
    short pad0a;
} SpriteEntry;

typedef struct {
    Sprite output[128];
    SpriteEntry entries[128];
    u16 count;
} SpriteQueue;

extern SpriteQueue *data_02093e24;
extern SpriteQueue *data_02093e28;

extern void func_02006170(int index, int order, int engine);

Sprite *func_020060f0(int engine, int order) {
    SpriteQueue *queue;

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
    if (queue->count < 128) {
        func_02006170(queue->count, order, engine);
        return &queue->entries[queue->count++].sprite;
    }
    return 0;
}
