#include "../game/ov020_duel_info.h"
#include "../game/ov020_position.h"
#include "../game/save.h"

extern int data_ov020_0227b188[2];
extern int data_ov020_0227b180[2];
extern int data_ov020_0227b178[2];
extern Ov020Point data_ov020_0227b190[2];

Ov020Point Ov020_GetPileBasePosition(int player, int area) {
    Ov020Point p;

    switch (area) {
    case 10:
        p.x = data_ov020_0227b188[(player == (gOv020_DuelInfo.localPlayer ^ 1)) ^ 1];
        p.y = data_ov020_0227b180[player == (gOv020_DuelInfo.localPlayer ^ 1)] +
                data_ov020_0227b178[player == (gOv020_DuelInfo.localPlayer ^ 1)];
        break;
    case 12:
        p.x = data_ov020_0227b188[(player == (gOv020_DuelInfo.localPlayer ^ 1)) ^ 1];
        p.y = data_ov020_0227b180[player == (gOv020_DuelInfo.localPlayer ^ 1)];
        break;
    case 13:
        p.x = data_ov020_0227b188[player == (gOv020_DuelInfo.localPlayer ^ 1)];
        p.y = data_ov020_0227b180[player == (gOv020_DuelInfo.localPlayer ^ 1)];
        break;
    case 14:
        p.x = data_ov020_0227b188[player == (gOv020_DuelInfo.localPlayer ^ 1)];
        p.y = data_ov020_0227b180[player == (gOv020_DuelInfo.localPlayer ^ 1)] +
                data_ov020_0227b178[player == (gOv020_DuelInfo.localPlayer ^ 1)];
        break;
    case 15: {
        Ov020Point *entry = &data_ov020_0227b190[player == (gOv020_DuelInfo.localPlayer ^ 1)];

        p.x = entry->x;
        p.y = entry->y;
        break;
    }
    }
    if (gSave.unk4_3) {
        p.x -= 48;
    }
    return p;
}
