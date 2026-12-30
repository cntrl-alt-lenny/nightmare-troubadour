typedef unsigned char u8;
typedef unsigned int u32;

typedef struct MemoryBlock {
    void *block;
    u32 group : 8;
    int next : 24;
} MemoryBlock;

typedef struct MemoryState {
    u8 pad0[0x18];
    int unk18;
} MemoryState;

typedef struct HeapInfo {
    u8 pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern MemoryBlock data_02094f80[];
extern int data_02096f80[];
extern HeapInfo data_02096f64;
extern MemoryState gMemoryState;

extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void func_02007418(int group) {
    MemoryBlock *blocks = data_02094f80;
    int index = data_02096f80[group];
    int next;

    data_02096f80[group] = -1;
    if (index == -1) {
        return;
    }
    for (;;) {
        next = blocks[index].next;
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, blocks[index].block);
        data_02094f80[index].block = 0;
        data_02094f80[index].next = -1;
        gMemoryState.unk18--;
        if (next == -1) {
            break;
        }
        index = next;
    }
}
