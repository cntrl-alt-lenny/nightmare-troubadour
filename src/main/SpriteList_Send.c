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

extern SpriteQueue *data_02093e24;
extern SpriteQueue *data_02093e28;

extern void MIi_CpuCopy16(const void *src, void *dst, int size);
extern void DC_FlushRange(void *start, u32 size);

void SpriteList_Send(int engine) {
    SpriteQueue *queue;
    int count;
    int order;
    int index;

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
    count = 0;
    for (order = 0; order < 0x20; order++) {
        index = queue->first[order];
        while (index != -1) {
            MIi_CpuCopy16(&queue->entries[index].sprite, &queue->output[count++], 6);
            index = queue->entries[index].next;
        }
    }
    DC_FlushRange(queue, sizeof(queue->output));
    queue->send(queue, 0, sizeof(queue->output));
}
