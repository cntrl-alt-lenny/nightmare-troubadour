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
    Ov020BoardCard top;
    Ov020BoardCard second;
    Ov020BoardLocation location;
    short count;
} Ov020PileView;

extern int Ov020_IsCardVisible(int player, int area, int index);
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern void Ov020_InitBoardCard(Ov020BoardCard *card, int cardId, Ov020BoardLocation *location);

void func_ov020_0225a440(Ov020PileView *pile, Ov020BoardCard *src, int onTop) {
    Ov020BoardLocation location;

    if (onTop != 0) {
        pile->top.active = src->active;
        pile->top.extraRotation = src->extraRotation;
        pile->top.angle = src->angle;
        pile->top.flip = src->flip;
        pile->top.moveTicks = src->moveTicks;
        pile->top.x = src->x;
        pile->top.y = src->y;
        pile->top.location = src->location;
        pile->top.cardId = src->cardId;
        pile->top.flashTicks = src->flashTicks;
        pile->count++;
        if (pile->count > 1) {
            location = pile->location;
            location.index = (u16)(location.area == 13 ? 1 : pile->count - 2);
            location.faceUp = (u16)Ov020_IsCardVisible(location.player, location.area,
                    location.index);
            location.battlePosition = 0;
            Ov020_InitBoardCard(&pile->second,
                    Ov020_GetRawCardIdAt(location.player, location.area, location.index),
                    &location);
        }
    } else {
        pile->second.active = src->active;
        pile->second.extraRotation = src->extraRotation;
        pile->second.angle = src->angle;
        pile->second.flip = src->flip;
        pile->second.moveTicks = src->moveTicks;
        pile->second.x = src->x;
        pile->second.y = src->y;
        pile->second.location = src->location;
        pile->second.cardId = src->cardId;
        pile->second.flashTicks = src->flashTicks;
        pile->count++;
    }
}
