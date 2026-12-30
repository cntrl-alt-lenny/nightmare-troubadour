#include <nitro/shared_work.h>
#include "game/types.h"
#include <nitro/os_sync.h>

typedef struct SharedState {
    void (*scene)(void);
    void (*vblank)(void);
    void (*unk8)(void);
    void (*unkc)(void);
    int (*unk10)(void);
    u32 unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
} SharedState;

typedef struct {
    char pad0[0x42];
    u16 unk42;
} Unk02094c60;

#define REG_VCOUNT (*(volatile u16 *)0x4000006)
#define LID_CLOSED 0x8000
#define RESET_KEYS 0x30c

extern SharedState gSharedState;
extern Unk02094c60 data_02094c60;

extern void func_02005d1c(void);
extern void func_020065f8(void);
extern void func_02006c24(void);
extern void Wireless_Update(void);
extern int PM_SetLCDPower(int power);
extern void Wireless_Shutdown(void);
extern void func_02050838(int a, int b, int c);
extern void GX_DispOn(void);
extern unsigned int func_02048c3c(void);
extern void VBlankIntrWait(void);
extern void func_02048334(u32 delay);
extern void OS_ResetSystem(unsigned int arg);
extern void func_020091d8(void);
extern int func_0201f4a4(int kind);
extern int func_0200d6a0(void);
extern int func_0200d478(void);
extern int func_0200ed34(void);
extern int func_0200d20c(void);

void func_0200683c(void) {
    for (;;) {
        func_02005d1c();
        func_020065f8();
        func_02006c24();
        Wireless_Update();
        if ((KEYS_FROM_ARM7 & LID_CLOSED) >> 15) {
            PM_SetLCDPower(0);
            Wireless_Shutdown();
            func_02050838(12, 0, 0);
            GX_DispOn();
        } else {
            PM_SetLCDPower(1);
            if (gSharedState.scene) {
                gSharedState.scene();
            }
        }
        if ((data_02094c60.unk42 & RESET_KEYS) == RESET_KEYS) {
            if (gSharedState.unk18 && (func_02048c3c() & 0xf0000000) == 0x80000000) {
                Wireless_Shutdown();
                VBlankIntrWait();
                VBlankIntrWait();
                VBlankIntrWait();
                PM_SetLCDPower(0);
                func_02048334(300);
                OS_ResetSystem(1);
            }
        } else {
            gSharedState.unk18 = 1;
        }
        func_020091d8();
        func_0201f4a4(1);
        OS_SleepThread(0);
        gSharedState.unk14 = 0;
        gSharedState.unk28 = gSharedState.unk24 - 1;
        gSharedState.unk24 = 0;
        gSharedState.unk2c++;
        if (gSharedState.unk20) {
            while (func_0200d6a0() || func_0200d478()) {}
            gSharedState.unk20 = 0;
        }
        if (gSharedState.unk1c) {
            while (func_0200ed34() || func_0200d20c() || func_0201f4a4(2) || func_0201f4a4(1)) {}
            gSharedState.unk1c = 0;
        } else {
            while ((int)REG_VCOUNT >= 191 && (int)REG_VCOUNT < 208) {
                if (gSharedState.unk10 && gSharedState.unk10()) {
                    break;
                }
                if (!func_0200ed34() && !func_0200d20c() && !func_0201f4a4(2)) {
                    break;
                }
            }
        }
    }
}
