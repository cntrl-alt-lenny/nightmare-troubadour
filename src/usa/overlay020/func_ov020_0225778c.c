#include "../game/ov020_position.h"
#include "../game/ov020_board.h"
#include "../game/ov020_duel_info.h"

extern void func_ov020_02257b74(Ov020Point *out, Ov020HandView *hand, int index);

int func_ov020_0225778c(Ov020HandView *hand, int x) {
    Ov020Point firstPosition;
    Ov020Point p;
    int first = hand->first;
    int offset, index;

    func_ov020_02257b74(&p, hand, first);
    firstPosition = p;
    if (hand->player == (gOv020_DuelInfo.localPlayer ^ 1)) {
        offset = -(x - (firstPosition.x + 10));
        index = offset / 21;
    } else {
        offset = x - (firstPosition.x - 10);
        index = offset / 21;
    }
    if (index >= (hand->count > 8 ? 8 : hand->count)) {
        return hand->count - 1;
    }
    if (index < 0) {
        index = 0;
    }
    return first + index;
}
