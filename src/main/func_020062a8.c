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

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern SpriteQueue *data_02093e24;
extern SpriteQueue *data_02093e28;
extern HeapInfo data_02096f64;

extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void func_020062a8(int engine) {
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
    func_02007320(queue);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, queue);
}
