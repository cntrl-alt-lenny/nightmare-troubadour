#include "game/wireless_library.h"

extern int func_020533f8(unsigned char *memory, unsigned int dma, unsigned int size);

int WM_Init(void *memory, unsigned int dma) {
    int result = func_020533f8(memory, dma, 0x1700);
    if (result == 0) {
        gWmSystemWork->skipStatusInvalidate = 0;
    }
    return result;
}
