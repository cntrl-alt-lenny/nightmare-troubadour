/* game/ov020_card_tables.h: the tables of overlay 20 that lead from a card number to its functions.
 * Proven: the offsets, and what each function is called for, from the code that calls it. */
#ifndef GAME_OV020_CARD_TABLES_H_
#define GAME_OV020_CARD_TABLES_H_

#include "../game/ov020_effect.h"

typedef int CardResolve(Ov020Effect *effect, Ov020Effect *previous);
typedef int CardFitsSlot(Ov020Effect *effect, int player, int slot);
typedef int CardCanActivate(Ov020Effect *effect, Ov020Effect *context);
typedef int CardStart(Ov020Effect *effect, Ov020Effect *previous);
typedef int CardChoose(Ov020Effect *effect, Ov020Effect *previous);
typedef int CardAiTest(Ov020Effect *effect, Ov020Effect *previous);
typedef int AreaActionTest(int player, int card);
typedef int AreaActionRun(int player, int card);
typedef void CardListFunction(int player, int card, int filter);
typedef int CardPlayerAction(int player);

/* What one card does; 0 where it has nothing of its own for that step. */
typedef struct {
    unsigned int card;
    CardResolve *resolve;           /* 0x04: carries the effect out */
    CardFitsSlot *fitsSlot;         /* 0x08: does the effect concern the card in this slot? */
    CardCanActivate *canActivate;   /* 0x0c: may it be used now? */
    CardStart *start;               /* 0x10: the first step: a question, a cost, a mark */
    CardChoose *choose;             /* 0x14: the second step, mostly the choice of a target */
} CardEffect;                       /* 0x18 bytes */

/* The computer's test whether to use a card. */
typedef struct {
    unsigned int card;
    CardAiTest *function;
} CardFunctionEntry;                /* 8 bytes */

/* A card that can act from the Extra Deck, the Deck or the Graveyard. */
typedef struct {
    unsigned int card;
    int area;
    AreaActionTest *test;
    AreaActionRun *run;
} AreaAction;                       /* 0x10 bytes */

extern const AreaAction gOv020_AreaActions[];

typedef struct {
    unsigned int card;
    CardListFunction *function;
} CardListEntry;

/* The list dispatchers use the label at the first function, four bytes into the table. */
typedef struct {
    CardListFunction *function;
    unsigned int nextCard;
} CardListColumn;

extern const CardListEntry gOv020_CardListHandlers[];
extern const CardListColumn data_ov020_0227bd24[];

extern const CardFunctionEntry gOv020_AiChainReplyRules[44];
extern const CardFunctionEntry gOv020_AiEventReplyCards[130];
extern const CardFunctionEntry gOv020_AiClosingPlayCards[43];
extern const CardFunctionEntry gOv020_AiOpeningPlayRules[46];
extern const CardFunctionEntry gOv020_AiBattleCards[4];
extern const CardFunctionEntry gOv020_AiCardRules[97];
extern const CardFunctionEntry gOv020_AiMainPhaseOneCards[139];
extern const CardEffect gOv020_Category0Effects[574];
extern const CardEffect gOv020_Category1EffectRecords[226];
extern const CardEffect gOv020_Category2EffectRecords[94];
extern const CardEffect gOv020_PlayerStartedEffects[107];

#endif /* GAME_OV020_CARD_TABLES_H_ */
