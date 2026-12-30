typedef struct WmSystemWork {
    char pad0[0x16];
    unsigned short unk16;
} WmSystemWork;

extern WmSystemWork *gWmSystemWork;
extern int func_020533f8(void *memory, unsigned int dma, unsigned int size);

int WM_Init(void *memory, unsigned int dma) {
    int result = func_020533f8(memory, dma, 0x1700);
    if (result == 0) {
        gWmSystemWork->unk16 = 0;
    }
    return result;
}
