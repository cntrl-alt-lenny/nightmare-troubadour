#ifndef GAME_IRQ_CONTROL_H_
#define GAME_IRQ_CONTROL_H_

#include "game/irq_callback.h"

extern int OS_DisableInterrupts_IrqAndFiq(void);
extern void OS_EnableInterrupts(void);
extern IrqCallback OS_GetIrqFunction(unsigned int mask);
extern void OS_RestoreInterrupts_IrqAndFiq(int state);
extern void OSi_CommonCallback(int tag, unsigned int data, int error);
extern void OSi_IrqHandlerDma0(void);
extern void OSi_IrqHandlerDma1(void);
extern void OSi_IrqHandlerDma2(void);
extern void OSi_IrqHandlerDma3(void);
extern void OSi_IrqHandlerTimer0(void);
extern void OSi_IrqHandlerTimer1(void);
extern void OSi_IrqHandlerTimer2(void);
extern void OSi_IrqHandlerTimer3(void);

#endif /* GAME_IRQ_CONTROL_H_ */
