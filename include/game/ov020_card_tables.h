/* game/ov020_card_tables.h: the tables of overlay 20 that lead from a card number to its functions.
 * Proven: the offsets, and what each function is called for, from the code that calls it. */
#ifndef GAME_OV020_CARD_TABLES_H_
#define GAME_OV020_CARD_TABLES_H_

/* The places of one table take functions with different parameters, so none are given here. */
typedef int CardFunction();

/* What one card does; 0 where it has nothing of its own for that step. */
typedef struct {
    unsigned int unk00;
    CardFunction *resolve;          /* 0x04: carries the effect out */
    CardFunction *fitsSlot;         /* 0x08: does the effect concern the card in this slot? */
    CardFunction *unk0c;
    CardFunction *start;            /* 0x10: the first step: a question, a cost, a mark */
    CardFunction *choose;           /* 0x14: the second step, mostly the choice of a target */
} CardEffect;                       /* 0x18 bytes */

/* A card that can act from the Extra Deck, the Deck or the Graveyard. */
typedef struct {
    unsigned int card;
    char unk04[0xc];
} AreaAction;                       /* 0x10 bytes */

extern const AreaAction gOv020_AreaActions[];

#endif /* GAME_OV020_CARD_TABLES_H_ */
