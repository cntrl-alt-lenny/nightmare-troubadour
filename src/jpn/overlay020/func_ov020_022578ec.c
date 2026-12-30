#include "../game/ov020_position.h"
#include "../game/ov020_board.h"
#include "../game/ov020_duel_info.h"
#include "../game/save.h"

extern int data_ov020_0227b168[2];
extern int data_ov020_0227b160[2];

void func_ov020_022578ec(Ov020Point *out, Ov020HandView *hand, int index) {
    Ov020Point p;
    int spacing, count, localPlayer, player, opponent;
    int lift;

    localPlayer = gOv020_DuelInfo.localPlayer;
    player = hand->player;
    opponent = localPlayer ^ 1;
    spacing = (1 - 2 * (player == opponent)) * 21;
    count = hand->count;
    if (count == 0) {
        p.x = 152;
    } else if (count <= 8) {
        p.x = 152 - ((count - 1) * spacing + (player == localPlayer)) / 2 + index * spacing;
    } else {
        int offset = index - hand->first;
        int base;

        if (offset < -1) {
            offset = -1;
        }
        base = data_ov020_0227b168[player == opponent];
        if (offset >= 8) {
            offset = 8;
        }
        p.x = base + offset * spacing;
    }
    lift = hand->shuffleTicks - 8;
    if (lift < 0) {
        lift = -lift;
    }
    lift = (8 - lift) * 3;
    p.y = data_ov020_0227b160[player == opponent] + (player == opponent ? -lift : lift);
    if (gSave.unk4_3) {
        p.x -= 48;
    }
    *out = p;
}
