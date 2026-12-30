#ifndef GAME_OV020_BATTLE_H_
#define GAME_OV020_BATTLE_H_

#include "game/ov020_areas.h"
#include "game/ov020_player.h"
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

/* One of the two cards in the battle. */
typedef struct {
    int player;
    int slot;
    char unk08[0x8];
    int id;
    char unk14[0x14];
} Ov020BattleCard;                  /* 0x28 bytes */

typedef struct {
    u32 amount;
    int unk04, slot;
    int target, unk10;
} Ov020BattleDamage;                /* 0x14 bytes */

/* The replay check compares the attacker and all five possible targets. */
typedef struct {
    char unk00[0x44];
} AttackSnapshot;                   /* 0x44 bytes */

typedef struct {
    int player;
    int other;
    int direct;                     /* 0x08: the attack goes to the other player */
    char unk0c[0xc];
    int replay;                     /* 0x18: choose again, also set for a repeat attack */
    int slot;                       /* 0x1c */
    int otherSlot;                  /* 0x20 */
    char unk24[0x54];
    Ov020BattleDamage damage[2];    /* 0x78 */
    Ov020Slot savedSlots[2];        /* 0xa0: attacker first, then target, regardless of player */
    AttackSnapshot unkd0;
} Ov020Battle;                      /* 0x114 bytes */

extern Ov020Battle gOv020_Battle;
#define BATTLE gOv020_Battle

#define PLAYER_OFFSET(p) (((p) & 1) * (int)sizeof(Ov020Player))

void Ov020_CalculateLiveBattleDamage(int apply);
int Ov020_CheckLastTurnLoneSide(int player);
void func_ov020_021bd300(void);
void func_ov020_021b6430(int apply, int cached);
void func_ov020_021b7bd8(int apply, int cached);
int Ov020_DidOpponentTakeBattleDamage(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_GetBattlePositionAt(int player, int area, int index);
int Ov020_IsLastTurnBattle(void);
void Ov020_RefreshBattleStats(int apply);
int Ov020_RunBattleStep(int player);
int func_ov020_02235b44(void);

extern Ov020BattleDamage gOv020_BattleDamage[];

#endif /* GAME_OV020_BATTLE_H_ */
