extern void OS_InitArena(void);
extern void PXI_Init(void);
extern void func_02046b84(void);
extern void func_020488a4(void);
extern void func_02046864(void);
extern void func_02048c20(void);
extern void OS_GiveWramToArm7AndStopDma0(void);
extern void OS_InitVAlarm(void);
extern void OSi_InitVramExclusive(void);
extern void func_02047b78(void);
extern void OS_InitReset(void);
extern void func_020549cc(void);
extern void CARD_Init(void);
extern void func_0205031c(void);

void func_0204856c(void) {
    OS_InitArena();
    PXI_Init();
    func_02046b84();
    func_020488a4();
    func_02046864();
    func_02048c20();
    OS_GiveWramToArm7AndStopDma0();
    OS_InitVAlarm();
    OSi_InitVramExclusive();
    func_02047b78();
    OS_InitReset();
    func_020549cc();
    CARD_Init();
    func_0205031c();
}
