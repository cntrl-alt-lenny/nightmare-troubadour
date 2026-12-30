#ifndef GAME_OV020_BOARD_H_
#define GAME_OV020_BOARD_H_

#include "game/types.h"

enum { HAND_WINDOW = 8, CARD_MOVE_TICKS = 8, HAND_SHUFFLE_TICKS = 16 };

/* The low halfword passed to the screen for a move or change of position. */
typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef union {
    u16 raw;
    Ov020BoardLocation location;
} Ov020BoardWord;

typedef struct Ov020BoardCard {
    s8 active;
    s8 extraRotation;
    s8 angle;                   /* 32 steps per turn */
    s8 flip;
    short moveTicks;
    short x, y;
    union { Ov020BoardLocation location; u16 rawLocation; }; /* 0x0a */
    int cardId;
    int flashTicks;
} Ov020BoardCard;               /* 0x14 */

typedef struct Ov020HandView {
    Ov020BoardCard cards[HAND_WINDOW];
    int player;                 /* 0xa0 */
    int count;
    int first;
    int arrowHold;  /* Negative for the previous card. */
    int previousHold;
    int shuffleTicks;
    int highlightedArrow;
    u32 revealed[4];            /* 0xbc, indexed by absolute hand index */
} Ov020HandView;                /* 0xcc */

typedef struct Ov020PileView {
    Ov020BoardCard top, second;
    Ov020BoardLocation location;
    short count;
} Ov020PileView;                /* 0x2c */

typedef struct Ov020BoardEntries {
    Ov020BoardCard field[2][11];
    Ov020BoardCard extra[2][5]; /* 0x1b8 */
    Ov020PileView piles[2][4];  /* 0x280 */
    Ov020HandView hands[2];     /* 0x3e0 */
} Ov020BoardEntries;

enum { SPRITE_EFFECT_SLOTS = 16, SMALL_CARD_SLOTS = 32, SMALL_CARD_BACK = 0x12800 };

typedef struct Ov020SpriteEffect {
    struct Script *script;
    int effectId;
} Ov020SpriteEffect;

typedef struct Ov020SpriteEffects {
    Ov020SpriteEffect slots[SPRITE_EFFECT_SLOTS];
    int unk80;
} Ov020SpriteEffects;
extern int gOv020_CardRotationAffines[2];

typedef struct Ov020SmallCardCache {
    int cardIds[SMALL_CARD_SLOTS];
    int ages[SMALL_CARD_SLOTS];
} Ov020SmallCardCache;

int Ov020_AreBoardCardsAnimating(Ov020BoardEntries *board);
void Ov020_ChangeBoardCardPosition(void *board, Ov020BoardLocation *location);
Ov020BoardCard *Ov020_FetchBoardCardEntry(
        Ov020BoardEntries *board, int player, int area, int index);
int Ov020_GetCardAnimationBusyValue(Ov020BoardCard *card);
void Ov020_InitBoardCard(Ov020BoardCard *card, int cardId, Ov020BoardLocation *location);
void Ov020_InitHandView(Ov020HandView *hand, int player);
void Ov020_InitPileView(Ov020PileView *pile, int player, int area);
void Ov020_InitSpriteEffects(Ov020SpriteEffects *effects);
int Ov020_IsHandAnimating(Ov020HandView *hand);
int Ov020_IsHandIndexInView(Ov020HandView *hand, int index);
int Ov020_IsPileAnimating(Ov020PileView *pile);
void Ov020_PrepareCardRotations(void);
void Ov020_RefreshHandView(Ov020HandView *hand, int index, int clearRevealed);
void Ov020_RefreshPileView(Ov020PileView *pile);
void Ov020_RemoveCardFromPileView(Ov020PileView *pile);
int Ov020_ScrollHandToCard(Ov020HandView *hand, int index);
Ov020BoardCard *Ov020_ScrollToHandCardEntry(Ov020HandView *hand, int index);
void Ov020_SwapBoardCards(
        Ov020BoardEntries *board, Ov020BoardLocation *src, Ov020BoardLocation *dst);
void Ov020_UpdateBoardCard(Ov020BoardCard *card);
void Ov020_UpdateHandView(Ov020HandView *hand);
void Ov020_UpdatePileView(Ov020PileView *pile);
void Ov020_UpdateSpriteEffects(Ov020SpriteEffect *slot);

typedef struct Ov020EffectPoint {
    int x, y, z;
} Ov020EffectPoint;

extern Ov020SpriteEffects data_ov020_02281bfc;

struct Script *func_ov020_02273bc4(Ov020SpriteEffect *slots, int effectId, int value,
        const Ov020EffectPoint *firstPosition, const Ov020EffectPoint *secondPosition);

#endif /* GAME_OV020_BOARD_H_ */
