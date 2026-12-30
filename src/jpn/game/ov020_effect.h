/* The record of one activated or pending effect. Apart from the chain in ov020_chain.h, so that a
 * file with its own view of the chain can still name the record. */
#ifndef GAME_OV020_EFFECT_H_
#define GAME_OV020_EFFECT_H_

#include "game/types.h"

enum { EVENT_CARD_DRAWN = 25, EVENT_SLOT_DEPARTURE = 27, EVENT_USE_SPELL_TRAP_TABLE = 35 };

typedef union {
    struct {
        u32 copy : 8;
        u32 controller : 1;
        u32 slot : 4;
        u32 battlePosition : 1;
        u32 countsAsDestroyed : 1;     /* destroyed, or a tribute queued in battle */
        u32 battleLoss : 1;
        u32 faceUp : 1;                /* The slot active bit. */
        u32 sourcePlayer : 1;           /* whose card or effect did it; can be the controller too */
        u32 destination : 4;
        u32 skipCheck : 1;
        u32 : 9;
    };
    u32 raw;
} SlotDepartureEvent;

typedef union {
    u32 raw;
    struct {
        u32 copy : 8;
        u32 : 1;
        u32 bit9 : 1;
        u32 sourcePlayer : 1;
        u32 destination : 4;
        u32 : 17;
    };
    struct { u32 : 8, player : 1, : 23; };
} Ov020PileDeparture;

/* The high half is unspecified on summon. Only bits 0 to 15 describe the card. */
typedef struct {
    u32 copy : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 position : 1;
    u32 faceUp : 1;
    u32 bit15 : 1;
    u32 unused : 16;
} Ov020SummonEvent;

typedef union {
    Ov020SummonEvent bits;
    u32 raw;
} Ov020SummonWord;

/* The pre-damage event leaves the direct bit unwritten. */
typedef struct {
    u32 amount : 16;
    u32 source : 1;
    u32 slot : 4;
    u32 target : 1;
    u32 targetSlot : 4;
    u32 direct : 1;
    u32 : 5;
} DamageEventBits;

typedef union {
    u32 packed;
    DamageEventBits bits;
} DamageEvent;

/* Each number in the chain's event list selects the view of the corresponding word. */
typedef union {
    struct {
        u32 copy : 8;
        u32 player : 1;
        u32 slot : 4;
        u32 : 2;
        u32 bit15 : 1;
        u32 unk0_16 : 1;
        u32 : 15;
    };
    u32 raw;
    DamageEvent damage;
    SlotDepartureEvent departure;
    struct { u32 : 9, bit9 : 1, : 22; };
    Ov020SummonEvent summon;
    struct { u32 copy : 8, player : 1, hasReason : 1, : 22; } draw;
} Ov020EventDetail;

typedef union {
    u16 raw;
    struct {
        u16 player : 1, slot : 4, copy : 8, state : 2;
    };
} Ov020PackedTarget;

typedef struct Ov020Effect {
    u16 id;
    union {
        u16 locationFlags;
        struct {
            u16 player : 1;
            u16 slot : 5;
            u16 event : 6;
            u16 category : 2;        /* selects the handler table */
            u16 swapPlayer : 1;      /* XOR with player for the acting side */
            u16 startOK : 1;
        };
    };
    union {
        u16 copyFlags;
        struct {
            u16 choiceOK : 1;
            u16 activationNegated : 1;
            u16 effectNegated : 1;
            u16 sendToGrave : 1;
            u16 trapsProtected : 1;
            u16 copy : 8;
            u16 targetCount : 3;
        };
    };
    struct { u16 choiceCount : 3, : 13; };
    union {
        Ov020PackedTarget packedTargets[5];
        u16 targets[5];
        struct { u16 index, unk0a, unk0c; } unk08;
        u16 discardChoice;
    };
    u16 unk12;
    union {                         /* 0x14: event details or effect-specific data */
        u32 value;
        SlotDepartureEvent departure;
        DamageEvent damage;
        Ov020EventDetail detail;
        u16 stats[2];
        struct {
            u32 eventCopy : 8;
            u32 eventPlayer : 1;
            u32 eventSlot : 4;
            u32 valueBit13 : 1;
            u32 valueBit14 : 1;
            u32 : 1;
            u32 valueBit16 : 1;
            u32 : 1;
            u32 : 4;
            u32 : 10;
        };
    };
} Ov020Effect;                      /* 0x18 bytes, also sent over the link */

/* Both write into the effect's targets: a chosen field slot, or a plain value. */
void Ov020_AddTarget(Ov020Effect *effect, int player, int slot);
void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);

/* Slot checks for immunity, targeting, destruction and equipping, respectively. */
int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);
int Ov020_CanEffectDestroySlot(Ov020Effect *card, int side, int slot, int check);

/* Build the list filter and record an off-field target. */
int Ov020_GetCardListArgument(Ov020Effect *self);

int func_ov020_022293b0(Ov020Effect *effect, Ov020Effect *context);
void Ov020_ChangeEquipTarget(u16 equip, u16 target);
int Ov020_CountFittingSlots(Ov020Effect *effect);
int Ov020_CountFittingSlotsOf(Ov020Effect *effect, int player);
int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
void Ov020_FlipCardByEffect(const Ov020Effect *effect, int player, int slot, int checkFlip);
int Ov020_GetFittingSlots(Ov020Effect *effect);
int Ov020_GetFittingSlotsInCurrentMode(Ov020Effect *effect);
int func_ov020_021be250(int player, int slot);
/* The effect holds five targets. Further targets wrap around a shared buffer. */
u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
/* Return one if the completed selection was a target pick. */
int Ov020_IsTargetPicked(void);
int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
int Ov020_IsUnaffectedBySpell(int player, int slot, int opposingEffect);

/* The link copies two effects together. The second also has its own label at +0x18. */
extern Ov020Effect data_ov020_0227dbb4[2];

#endif /* GAME_OV020_EFFECT_H_ */
