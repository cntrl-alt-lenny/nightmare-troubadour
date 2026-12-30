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

void func_02006170(int index, int order, int engine) {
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
    queue->entries[index].next = queue->first[order];
    queue->first[order] = index;
}
