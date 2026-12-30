extern void OS_InitArena(void);
extern void PXI_Init(void);
extern void func_02046b44(void);
extern void func_02048864(void);
extern void func_02046824(void);
extern void func_02048be0(void);
extern void OS_GiveWramToArm7AndStopDma0(void);
extern void OS_InitVAlarm(void);
extern void OSi_InitVramExclusive(void);
extern void func_02047b38(void);
extern void OS_InitReset(void);
extern void func_0205498c(void);
extern void CARD_Init(void);
extern void func_020502dc(void);

void func_0204852c(void) {
    OS_InitArena();
    PXI_Init();
    func_02046b44();
    func_02048864();
    func_02046824();
    func_02048be0();
    OS_GiveWramToArm7AndStopDma0();
    OS_InitVAlarm();
    OSi_InitVramExclusive();
    func_02047b38();
    OS_InitReset();
    func_0205498c();
    CARD_Init();
    func_020502dc();
}
