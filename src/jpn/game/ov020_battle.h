#ifndef GAME_OV020_BATTLE_H_
#define GAME_OV020_BATTLE_H_

#include "game/ov020_areas.h"
#include "../game/ov020_player.h"
#include "game/types.h"
#include "ov020_effect.h"

enum { PICK_TARGET = 11, PICK_TARGET_MASK = 1 << PICK_TARGET };

/* Indices into the battle step table gOv020_BattleSteps. */
enum {
    START_BATTLE = 0,
    CHOOSE_ATTACKER = 1,
    CHOOSE_TARGET = 2,
    FINISH_ATTACK = 11,
    END_BATTLE = 12,
    BATTLE_CLEANUP = 13
};

enum {
    EVENT_CALCULATE_DAMAGE = 13,
    EVENT_BEFORE_DAMAGE = 14,
    EVENT_DAMAGE = 15,
    EVENT_ATTACK = 18,
    EVENT_REPLY = 19,
    EVENT_BEFORE_CALCULATION = 20,
    EVENT_AFTER_DAMAGE = 21,
    EVENT_DESTROYED = 22,
    EVENT_END_BATTLE = 23
};

#define CARD_TRIGGER(bits, p, s, id) \
    ((((u32)(p) << 31) & 0x80000000) | (bits) | (((u32)(s) << 16) & 0x1f0000) | ((id) & 0xffff))

/* One of the two cards in the battle. */
typedef struct {
    int player;
    int slot;
    int mode;                       /* 0x08: not 0 when the card defends */
    int packed;                     /* 0x0c: the copy of the card, index * 2 + player */
    u32 id;
    u32 atk, def;
    int destroy;                    /* 0x1c */
    int unk20, unk24;
} Ov020BattleCard;                  /* 0x28 bytes */

typedef struct {
    u32 amount;
    int source, slot;
    int target, targetSlot;
} Ov020BattleDamage;                /* 0x14 bytes */

/* The replay check compares the attacker and all five possible targets. */
typedef struct {
    int attackerCopy;
    int attackerCount;
    int targetCopy[MONSTER_SLOTS];
    int targetCount[MONSTER_SLOTS];
    int canAttack[MONSTER_SLOTS];
} AttackSnapshot;                   /* 0x44 bytes */

typedef struct {
    int player;
    int other;
    int direct;                     /* 0x08: the attack goes to the other player */
    int unk0c;
    int fieldCostHandled;           /* 0x10: Gravekeeper's Servant and Toll */
    int shortRoute;                 /* 0x14: request 20 starts in step 6 */
    int replay;                     /* 0x18: choose again, also set for a repeat attack */
    int slot;                       /* 0x1c */
    int otherSlot;                  /* 0x20 */
    int revealedId;                 /* 0x24: raw ID of the face-down target, else zero */
    Ov020BattleCard sides[2];       /* 0x28 */
    Ov020BattleDamage damage[2];    /* 0x78 */
    Ov020Slot savedSlots[2];        /* 0xa0: attacker first, then target, regardless of player */
    AttackSnapshot snapshot;        /* 0xd0 */
} Ov020Battle;                      /* 0x114 bytes */

typedef union {
    struct {
        u32 copy : 8;
        u32 player : 1;
        u32 slot : 4;
        u32 mode : 1;
        u32 revealed : 1;
        u32 unk15 : 1;
        u32 : 1;
        u32 : 15;
    } bits;
    u32 packed;
} FlipEvent;

extern Ov020Battle gOv020_Battle;
#define BATTLE gOv020_Battle

#define PLAYER_OFFSET(p) (((p) & 1) * (int)sizeof(Ov020Player))

void Ov020_CalculateLiveBattleDamage(int apply);
int Ov020_CheckLastTurnLoneSide(int player);
void func_ov020_021bb108(void);
void func_ov020_021b4290(int apply, int cached);
void func_ov020_021b5a38(int apply, int cached);
int Ov020_DidOpponentTakeBattleDamage(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_GetBattlePositionAt(int player, int area, int index);
int Ov020_IsLastTurnBattle(void);
void Ov020_RefreshBattleStats(int apply);
int Ov020_RunBattleStep(int player);
int func_ov020_0223375c(void);

/* Interior labels at one field in each of the two battle cards. */
typedef struct {
    int value;
    u8 pad4[sizeof(Ov020BattleCard) - sizeof(int)];
} Ov020BattleWord;

extern Ov020BattleWord data_ov020_0227d2d0[];
extern Ov020BattleCard data_ov020_0227d2c8[];
extern AttackSnapshot data_ov020_0227d370;
extern Ov020BattleDamage gOv020_BattleDamage[];

#endif /* GAME_OV020_BATTLE_H_ */
