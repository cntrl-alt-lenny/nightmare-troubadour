typedef signed char s8;
typedef unsigned short u16;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef struct {
    s8 active;
    s8 extraRotation;
    s8 angle;
    s8 flip;
    short moveTicks;
    short x, y;
    Ov020BoardLocation location;
    int cardId;
    int flashTicks;
} Ov020BoardCard;

typedef struct {
    int x;
    int y;
} Ov020Point;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

typedef struct Ov020BoardEntries Ov020BoardEntries;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Ov020BoardEntries data_ov020_02282ec4;

extern void func_ov020_02268c9c(Ov020Point *out, void *board, int player, int area, int index);

void Ov020_InitBoardCard(Ov020BoardCard *card, int cardId, Ov020BoardLocation *location) {
    Ov020Point point;
    Ov020Point out;

    card->active = 1;
    card->cardId = cardId;
    card->location = *location;
    card->moveTicks = 0;
    card->flip = card->location.faceUp << 3;
    card->angle = (((card->location.player == (gOv020_DuelInfo.localPlayer ^ 1)) * 2 -
            card->location.battlePosition) & 3) << 3;
    func_ov020_02268c9c(&out, &data_ov020_02282ec4, card->location.player, card->location.area,
            card->location.index);
    point = out;
    card->x = point.x;
    card->y = point.y;
    card->flashTicks = 0;
}
