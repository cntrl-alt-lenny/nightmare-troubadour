#include <nnsys/gfd.h>
extern int func_02032864(VramNode **freeBlocks, VramNode **spareBlocks, unsigned int *address,
        unsigned int size, unsigned int alignment);

int func_020329a8(VramNode **freeBlocks, VramNode **spareBlocks, unsigned int *address, unsigned int size) {
    return func_02032864(freeBlocks, spareBlocks, address, size, 0);
}
