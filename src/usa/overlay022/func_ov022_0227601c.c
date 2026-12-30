#include "../game/ov022_shared.h"
#include "../game/scene2d.h"

extern int Wireless_GetLinkLevel(void);
extern int Wireless_GetActivity(void);
extern void func_ov022_0227615c(Ov022_0225f320 *arg0, int x, int y, u32 frame);
extern void func_ov022_022769fc(void);

void func_ov022_0227601c(void) {
    Ov022_02267e44 *scene = &data_ov022_0227ed84;
    int icon;

    func_ov022_02276404(&data_ov022_0228182c, 1, 0xf0, 0, 0, Wireless_GetLinkLevel() + 8);
    func_ov022_0227615c(&data_ov022_0228196c, 0x80, 0x5a, scene->unk0);
    REG_BG3OFS = (scene->unk0 / 4) & 0x1ff;
    REG_DB_BG3OFS = (scene->unk0 / 4) & 0x1ff;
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
    func_ov022_02276404(&scene->unk2aa8, 1, 0x68, 0x40, 0, icon);
    func_ov022_022769fc();
}
