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

typedef struct HeapInfo {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;
extern SpriteQueue *data_02093e24;
extern SpriteQueue *data_02093e28;

extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);
extern void func_020063b0(int engine);

void func_02006308(int engines) {
    SpriteQueue *queue;

    if (engines & 1) {
        queue = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, sizeof(SpriteQueue), 4);
        if (queue != 0) {
            func_02007564(queue, 1);
        }
        data_02093e24 = queue;
        func_020063b0(1);
    }
    if (engines & 2) {
        queue = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, sizeof(SpriteQueue), 4);
        if (queue != 0) {
            func_02007564(queue, 1);
        }
        data_02093e28 = queue;
        func_020063b0(2);
    }
}
