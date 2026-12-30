typedef struct SpriteEntry {
    int unk0;
    int unk4;
    short next;
    short unka;
} SpriteEntry;

typedef struct SpriteQueue {
    unsigned char output[0x400];
    SpriteEntry entries[0x80];
    short count;
    short first[0x20];
} SpriteQueue;

extern SpriteQueue *data_02093e24;
extern SpriteQueue *data_02093e28;

extern void func_020061cc(int engine);

void SpriteList_Clear(int engine) {
    SpriteQueue *queue;
    int order;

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
    for (order = 0; order < 0x20; order++) {
        queue->first[order] = -1;
    }
    queue->count = 0;
    func_020061cc(engine);
}
