typedef struct {
    char pad0[0xa0];
    int player;
    int count;
    int first;
} Ov020HandView;

typedef struct {
    int x;
    int y;
} Ov020Point;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

extern Ov020DuelInfo gOv020_DuelInfo;

extern void func_ov020_02259d40(Ov020Point *out, Ov020HandView *hand, int index);

int func_ov020_02259958(Ov020HandView *hand, int x) {
    Ov020Point firstPosition;
    Ov020Point p;
    int first = hand->first;
    int offset, index;

    func_ov020_02259d40(&p, hand, first);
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
