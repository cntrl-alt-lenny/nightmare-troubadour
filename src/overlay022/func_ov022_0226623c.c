#include "game/save.h"
#include "game/ov022_shared.h"

extern unsigned int Touch_IsHeld(void);
extern u32 func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern void func_ov022_022668a4(void);
extern void func_ov022_022667f4(int value);
extern void func_ov022_0226679c(void);
extern void func_ov022_02266844(void);
extern void func_ov022_02266748(void);
extern void func_ov022_022666e4(void);
extern void func_ov022_02266a28(int arg0);
extern BOOL Wireless_IsParent(void);
extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern void func_ov022_022674e0(void);
extern int Script_CountFrame(void);

void func_ov022_0226623c(void) {
    Ov022_02267e44 *work = &data_ov022_02267e44;

    if (work->unk4c != 0) {
        return;
    }
    if (work->unk48 != 0xd) {
        if (Touch_IsHeld() || func_02006590()) {
            int x;
            int y;

            Touch_GetPoint(&x, &y);
            if (x >= 0xe0 && x < 0xf8 && y >= 0xa4 && y < 0xbc) {
                work->unk84 = 1;
                if (func_02006590()) {
                    func_ov022_022668a4();
                }
            }
            if (work->unk11c4[1] != 0 && work->unk120c[0] == 0) {
                if (y >= 0x2a && y < 0x41 && x >= 0x45 &&
                    x < (work->unk11c4[1] - 1) * 25 + 0x56) {
                    if ((x - 0x45) % 25 < 17) {
                        if (work->unk1204[1] != (x - 0x45) / 25) {
                            func_ov022_022667f4((x - 0x45) / 25);
                        }
                    } else {
                        work->unk50 = 1;
                    }
                }
                if (x >= 0xad && x < 0xed && y >= 0xf && y < 0x27) {
                    work->unk1224 = 1;
                    if (func_02006590()) {
                        func_ov022_0226679c();
                    }
                }
            }
            if (work->unk11c4[0] != 0) {
                if (y >= 0x67 && y < 0x74 && x >= 0x3b && x < 0x7a) {
                    work->unk80 = 1;
                    if (func_02006590()) {
                        func_ov022_02266844();
                    }
                }
                if (y >= 0x76 && y < 0x8d && x >= 0x45 &&
                    x < (work->unk11c4[0] - 1) * 25 + 0x56) {
                    if ((x - 0x45) % 25 < 17) {
                        work->unk1220 = (x - 0x45) / 25;
                    }
                }
            } else if (x >= 0x3b && x < 0xf3 && y >= 0x67 && y < 0x99) {
                work->unk80 = 1;
                if (func_02006590()) {
                    func_ov022_02266844();
                }
            }
        } else if (data_02094c60.unk44 & 0x400) {
            work->unk84 = 1;
            func_ov022_022668a4();
        } else if (data_02094c60.unk44 & 0x800) {
            work->unk80 = 1;
            func_ov022_02266844();
        } else if (work->unk120c[0] == 0) {
            if (data_02094c60.unk44 & 1) {
                if (work->unk11c4[1] != 0) {
                    work->unk1224 = 1;
                    func_ov022_0226679c();
                }
            } else if (data_02094c60.unk44 & 0x10) {
                if (work->unk1204[1] < work->unk11c4[1] - 1) {
                    func_ov022_022667f4(work->unk1204[1] + 1);
                }
            } else if (data_02094c60.unk44 & 0x20) {
                if (work->unk1204[1] > 0) {
                    func_ov022_022667f4(work->unk1204[1] - 1);
                }
            }
        }
    } else if (work->unk1214[0] == 0) {
        if (Touch_IsHeld() || func_02006590()) {
            int x;
            int y;

            Touch_GetPoint(&x, &y);
            if (y >= 0xa4 && y < 0xbc) {
                if (x >= (gSave.language >= 1 ? 8 : 0x18) && x < 0xa0) {
                    work->unk80 = 1;
                    if (func_02006590()) {
                        func_ov022_02266748();
                    }
                }
                if (x >= 0xa8 && x < 0xf8) {
                    work->unk84 = 1;
                    if (func_02006590()) {
                        func_ov022_022666e4();
                    }
                }
            }
        } else if (data_02094c60.unk44 & 1) {
            work->unk80 = 1;
            func_ov022_02266748();
        } else if (data_02094c60.unk44 & 2) {
            work->unk84 = 1;
            func_ov022_022666e4();
        }
    } else {
        int frame = work->unk1214[1];

        if (work->unk1214[0] <= frame) {
            frame = work->unk1214[0];
        }
        if (frame == 0x40) {
            func_ov022_02266a28(2);
        }
        if (Wireless_IsParent() && frame == 0xc0) {
            u16 packet = 0x10;

            Wireless_Send(6, &packet, sizeof(packet));
        }
    }
    func_ov022_022674e0();
    Script_CountFrame();
}
