typedef struct MemoryBlock {
    unsigned int start;
    unsigned int size;
    struct MemoryBlock *previous;
    struct MemoryBlock *next;
} MemoryBlock;

extern int func_02034900(MemoryBlock **freeBlocks, MemoryBlock **spareBlocks, unsigned int *address,
        unsigned int size, unsigned int alignment);

int func_02034a44(MemoryBlock **freeBlocks, MemoryBlock **spareBlocks, unsigned int *address, unsigned int size) {
    return func_02034900(freeBlocks, spareBlocks, address, size, 0);
}
