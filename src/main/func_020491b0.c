extern void OS_InitArena(void);
extern void PXI_Init(void);
extern void func_020477ec(void);
extern void func_020494e8(void);
extern void func_020474cc(void);
extern void func_02049864(void);
extern void OS_GiveWramToArm7AndStopDma0(void);
extern void OS_InitVAlarm(void);
extern void OSi_InitVramExclusive(void);
extern void func_020487e0(void);
extern void OS_InitReset(void);
extern void func_02055668(void);
extern void CARD_Init(void);
extern void func_02050fa8(void);

void func_020491b0(void) {
    OS_InitArena();
    PXI_Init();
    func_020477ec();
    func_020494e8();
    func_020474cc();
    func_02049864();
    OS_GiveWramToArm7AndStopDma0();
    OS_InitVAlarm();
    OSi_InitVramExclusive();
    func_020487e0();
    OS_InitReset();
    func_02055668();
    CARD_Init();
    func_02050fa8();
}
