#ifndef GAME_PXI_CALLBACKS_H_
#define GAME_PXI_CALLBACKS_H_

/* Tag 10 carries a wireless event address. Other channels encode a
 * command in the same 26-bit field and read its bits as an unsigned int. */
extern void (*gPxiFifoCallbacks[32])(int, void *, int);

extern void InitPXI(void);
extern void PXI_InitFifo(void);
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, void *, int));
extern void PXIi_HandlerRecvFifoNotEmpty(void);
extern void PxiFifoCallback(int slot, void *payload, int error);

typedef union {
    unsigned int raw;
    struct {
        unsigned int tag : 5;
        unsigned int error : 1;
        unsigned int data : 26;
    } bits;
} PxiWord;

#endif
