#include "game/ov022_shared.h"

#define REG_BG3OFS (*(volatile u32 *)0x0400001c)
#define REG_BG3OFS_SUB (*(volatile u32 *)0x0400101c)

extern Ov022_02267e44 data_ov022_02267e44;
extern Ov022_02267e44Part2AA8 data_ov022_0226a8ec;
extern Ov022_0225f13c data_ov022_0226aa2c;

extern int Wireless_GetLinkLevel(void);
extern int Wireless_GetActivity(void);
extern void func_ov022_0225f3e4(Ov022_02267e44Part2AA8 *arg0, int arg1, int x, int y, int arg4, int arg5);
extern void func_ov022_0225f13c(Ov022_0225f13c *arg0, int x, int y, u32 frame);
extern void func_ov022_0225f9dc(void);

void func_ov022_0225effc(void) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
    int icon;

    func_ov022_0225f3e4(&data_ov022_0226a8ec, 1, 0xf0, 0, 0, Wireless_GetLinkLevel() + 8);
    func_ov022_0225f13c(&data_ov022_0226aa2c, 0x80, 0x5a, scene->unk0);
    REG_BG3OFS = (scene->unk0 / 4) & 0x1ff;
    REG_BG3OFS_SUB = (scene->unk0 / 4) & 0x1ff;
    icon = 1;
    switch (scene->unk44) {
    case 1:
        switch (Wireless_GetActivity()) {
        case 4:
            icon = 6;
            break;
        case 5:
            icon = 6;
            break;
        default:
            icon = 2;
            break;
        }
        break;
    case 2:
        switch (Wireless_GetActivity()) {
        case 1:
            icon = 3;
            break;
        case 2:
            icon = 4;
            break;
        }
        break;
    case 3:
        icon = 5;
        break;
    }
    func_ov022_0225f3e4(&scene->unk2aa8, 1, 0x68, 0x40, 0, icon);
    func_ov022_0225f9dc();
}
