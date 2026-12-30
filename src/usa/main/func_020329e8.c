#include <nnsys/gfd.h>
extern int func_020328a4(VramNode **freeBlocks, VramNode **spareBlocks, unsigned int *address,
        unsigned int size, unsigned int alignment);

int func_020329e8(VramNode **freeBlocks, VramNode **spareBlocks, unsigned int *address, unsigned int size) {
    return func_020328a4(freeBlocks, spareBlocks, address, size, 0);
}
