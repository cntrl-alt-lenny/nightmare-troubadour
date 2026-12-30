#include <nnsys/gfd.h>
extern int func_02034900(VramNode **freeBlocks, VramNode **spareBlocks, unsigned int *address,
        unsigned int size, unsigned int alignment);

int func_02034a44(VramNode **freeBlocks, VramNode **spareBlocks, unsigned int *address, unsigned int size) {
    return func_02034900(freeBlocks, spareBlocks, address, size, 0);
}
