typedef unsigned int u32;

typedef struct {
    char pad0[0xa0];
    int player;
    int count;
    int first;
    int arrowHold;
    char padB0[8];
    int highlightedArrow;
} Ov020HandView;

typedef struct {
    int x;
    int y;
} Ov020Point;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    int unk0;
    u32 version : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Struct_02096fa8 data_02096fa8;
extern int data_ov020_0227d784[2];
extern int data_ov020_0227d794[2];

extern void func_ov020_02259d40(Ov020Point *out, Ov020HandView *hand, int index);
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

    func_ov020_02259d40(&position, hand, first);
    *out = position;
    return first;
}

int func_ov020_02259a28(Ov020HandView *hand, int x, int y) {
    Ov020Point point;
    int distance, hold;

    distance = y - (data_ov020_0227d784[hand->player == (gOv020_DuelInfo.localPlayer ^ 1)] - 11);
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
        if (data_02096fa8.unk4_3) {
            x += 48;
        }
        if ((u32)canLeft(hand) > 0) {
            distance = data_ov020_0227d794[hand->player == (gOv020_DuelInfo.localPlayer ^ 1)];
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
            distance = data_ov020_0227d794[(hand->player == (gOv020_DuelInfo.localPlayer ^ 1)) ^ 1];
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
