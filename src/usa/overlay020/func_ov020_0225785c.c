#include "../game/ov020_position.h"
#include "../game/ov020_board.h"
#include "../game/ov020_duel_info.h"
#include "../game/save.h"

extern int data_ov020_0227b3f4[2];
extern int data_ov020_0227b404[2];

extern void func_ov020_02257b74(Ov020Point *out, Ov020HandView *hand, int index);
extern u32 Touch_IsPressed(void);
extern u32 Touch_IsHeld(void);

static inline int canLeft(Ov020HandView *hand) {
    if (hand->first > 0) {
        return 1;
    } else {
        return 0;
    }
}

static inline int canRight(Ov020HandView *hand) {
    if (hand->first < hand->count - 8) {
        return 1;
    } else {
        return 0;
    }
}

static inline int getFirstPosition(Ov020Point *out, Ov020HandView *hand) {
    Ov020Point position;
    int first = hand->first;

    func_ov020_02257b74(&position, hand, first);
    *out = position;
    return first;
}

int func_ov020_0225785c(Ov020HandView *hand, int x, int y) {
    Ov020Point point;
    int distance, hold;

    distance = y - (data_ov020_0227b3f4[hand->player == (gOv020_DuelInfo.localPlayer ^ 1)] - 11);
    if (distance >= 0 && distance < 23) {
        int first = getFirstPosition(&point, hand);

        if (hand->player == (gOv020_DuelInfo.localPlayer ^ 1)) {
            int offset, column;

            offset = -(x - (point.x + 10));
            column = offset / 21;
            if (offset >= 0 && column < (hand->count > 8 ? 8 : hand->count)) {
                if (offset % 21 < 2) {
                    return -1;
                }
                return column + first;
            }
        } else {
            int offset, column;

            offset = x - (point.x - 10);
            column = offset / 21;
            if (offset >= 0 && column < (hand->count > 8 ? 8 : hand->count)) {
                if (offset % 21 < 2) {
                    return -1;
                }
                return column + first;
            }
        }
        if (gSave.unk4_3) {
            x += 48;
        }
        if ((u32)canLeft(hand) > 0) {
            distance = data_ov020_0227b404[hand->player == (gOv020_DuelInfo.localPlayer ^ 1)];
            if (x >= distance - 12 && x < distance + 12) {
                hand->highlightedArrow = -1;
                if (Touch_IsPressed()) {
                    return hand->first - 1;
                }
                if (Touch_IsHeld()) {
                    hold = hand->arrowHold - 1;
                    if (hold >= -1) {
                        hold = -1;
                    }
                    hand->arrowHold = hold;
                    if (hand->arrowHold < -16) {
                        hand->arrowHold = 0;
                        return hand->first - 1;
                    }
                }
            }
        }
        if ((u32)canRight(hand) > 0) {
            distance = data_ov020_0227b404[(hand->player == (gOv020_DuelInfo.localPlayer ^ 1)) ^ 1];
            if (x >= distance - 12 && x < distance + 12) {
                hand->highlightedArrow = 1;
                if (Touch_IsPressed()) {
                    return hand->first + 8;
                }
                if (Touch_IsHeld()) {
                    hold = hand->arrowHold + 1;
                    if (hold < 1) {
                        hold = 1;
                    }
                    hand->arrowHold = hold;
                    if (hand->arrowHold > 16) {
                        hand->arrowHold = 0;
                        return hand->first + 8;
                    }
                }
            }
        }
    }
    return -1;
}
