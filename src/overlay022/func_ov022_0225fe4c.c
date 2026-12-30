#include "game/ov022_shared.h"
#include "game/scene2d.h"

#define REG_DB_BG1OFS (*(volatile u32 *)0x4001014)
#define REG_DB_BG2OFS (*(volatile u32 *)0x4001018)

extern Ov022_02267e44 data_ov022_02267e44;

extern void func_ov022_02260474(int row);
extern void func_ov022_02260068(void);
extern void func_ov022_0225f3e4(Ov022_02267e44Part2AA8 *arg0, int arg1, int x, int y, int arg4, int arg5);
extern int func_ov000_021b6cbc(Ov022_02267e44Part1DC *scrollBar);
extern int Wireless_GetState(void);

static inline void SetBg1Offset(int x, int y) {
    REG_DB_BG1OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

static inline void SetBg2Offset(int x, int y) {
    REG_DB_BG2OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void func_ov022_0225fe4c(void) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
    int i;

    if (scene->unk48 > 3) {
        return;
    }
    for (i = 0; i < 4; i++) {
        func_ov022_02260474(i + scene->unk88 / 64);
    }
    func_ov022_02260068();
    SetBg1Offset(-10 - scene->unk70 + scene->unk98, (scene->unk88 - 4) & 0xff);
    SetBg2Offset(-12 - scene->unk70 + scene->unk98, (scene->unk88 - 4) & 0xff);
    if (scene->unk70 <= 0x100 && scene->unk7c >= 3) {
        func_ov022_0225f3e4((Ov022_02267e44Part2AA8 *)&scene->unk2B40, 2, 0xe8, 0x40, 2, 0x29);
        func_ov022_0225f3e4((Ov022_02267e44Part2AA8 *)&scene->unk2B40, 2, 0xf0, scene->unk1dc.unkc_26 == 1, 2, 0x18);
        func_ov022_0225f3e4((Ov022_02267e44Part2AA8 *)&scene->unk2B40, 2, 0xf0, func_ov000_021b6cbc(&scene->unk1dc), 2, scene->unk1dc.unkc_26 == 3 ? 0x2a : 0x17);
        func_ov022_0225f3e4((Ov022_02267e44Part2AA8 *)&scene->unk2B40, 2, 0xf0, (scene->unk1dc.unkc_26 == 5) + 0x93, 2, 0x19);
    }
    for (i = 0; i < 7; i++) {
        NNS_G2dTickCellAnimation(scene->unk2B40.unk10[i + 1], 0x1000);
    }
    if (Wireless_GetState() == 3) {
        if (scene->unk70 < 0x200) {
            scene->unk70 += 0x40;
        }
    } else {
        if (scene->unk70 > 0) {
            scene->unk70 -= 0x40;
        }
    }
    scene->unk90 = scene->unk8c;
}
