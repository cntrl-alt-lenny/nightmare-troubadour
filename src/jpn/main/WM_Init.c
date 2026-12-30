#include "../game/wireless_library.h"

extern int func_0205272c(unsigned char *memory, unsigned int dma, unsigned int size);

int WM_Init(void *memory, unsigned int dma) {
    int result = func_0205272c(memory, dma, 0x1700);
    if (result == 0) {
        gWmSystemWork->skipStatusInvalidate = 0;
    }
    return result;
}
