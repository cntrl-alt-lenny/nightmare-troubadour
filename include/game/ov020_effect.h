/* The record of one activated or pending effect. Apart from the chain in ov020_chain.h, so that a
 * file with its own view of the chain can still name the record. */
#ifndef GAME_OV020_EFFECT_H_
#define GAME_OV020_EFFECT_H_

#include "types.h"

/* Ov020_FindEffectRecord redirects category 2 to the Spell/Trap table for event 35. */
enum { EVENT_CARD_DRAWN = 25, EVENT_SLOT_DEPARTURE = 27, EVENT_USE_SPELL_TRAP_TABLE = 35 };

typedef union {
    struct {
        u32 copy : 9;
        u32 controller : 1;
        u32 slot : 4;
        u32 battlePosition : 1;
        u32 countsAsDestroyed : 1;     /* destroyed, or a tribute queued in battle */
        u32 battleLoss : 1;
        u32 faceUp : 1;                /* The slot active bit. */
        u32 sourcePlayer : 1;           /* whose card or effect did it; can be the controller too */
        u32 destination : 4;
        u32 skipCheck : 1;
        u32 pad24 : 8;
    };
    u32 raw;
} SlotDepartureEvent;

typedef union {
    u32 raw;
    struct {
        u32 copy : 9;
        u32 handPlayer : 1;
        u32 bit10 : 1;
        u32 sourcePlayer : 1;
        u32 destination : 4;
        u32 : 16;
    };
    struct { u32 : 9, player : 1, : 22; };
} Ov020PileDeparture;

typedef Ov020PileDeparture HandDeparture;

typedef struct {
    u32 copy : 9;
    u32 player : 1;
    u32 slot : 4;
    u32 position : 1;
    u32 faceUp : 1;
    u32 opposingSide : 1;
    u32 flag17 : 1;
    u32 distinct : 2;               /* adjacent repeats count as one tribute */
    u32 : 12;
} Ov020SummonEvent;

/* The pre-damage event leaves the direct bit unwritten. */
typedef union {
    u32 packed;
    struct {
        u32 amount : 16;
        u32 source : 1;
        u32 slot : 4;
        u32 target : 1;
        u32 targetSlot : 4;
        u32 direct : 1;
        u32 pad27 : 5;
    } bits;
} DamageEvent;

/* Each number in the chain's event list selects the view of the corresponding word. */
typedef union {
    struct {
        u32 copy : 9;
        u32 player : 1;
        u32 slot : 4;
        u32 : 2;
        u32 bit16 : 1;
        u32 : 15;
    };
    u32 raw;
    DamageEvent damage;
    SlotDepartureEvent departure;
    struct { u32 : 10, bit10 : 1, : 21; };
    Ov020SummonEvent summon;
    struct { u32 copy : 9, player : 1, hasReason : 1, : 21; } draw;
} Ov020EventDetail;

typedef struct {
    u16 player : 1, slot : 4, copy : 9, state : 2;
} Ov020PackedTarget;

typedef union {
    u16 raw[128];
    Ov020PackedTarget packed[128];
} Ov020TargetRing;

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
            u16 modifiedByReply : 1;
            u16 copy : 9;
            u16 unk15 : 1;
        };
    };
    union {
        /* choiceCount also selects the next choice to test. */
        struct { u16 targetCount : 8, choiceCount : 8; };
        struct { u16 : 8, statStored : 8; };
        struct { u16 : 8, testStage : 8; };
    };
    union {
        Ov020PackedTarget packedTargets[5];
        u16 targets[5];             /* Further targets use the shared ring at 022ce720. */
        struct { u16 index, tributeCount, ownerMask; } ritual;
        struct { u16 slotMasks[2], removedCount; } removal;
        u16 discardChoice;
    };
    u16 targetBase;
    union {                         /* 0x14: event details or effect-specific data */
        u32 value;
        SlotDepartureEvent departure;
        DamageEvent damage;
        Ov020EventDetail detail;
        u16 stats[2];
        HandDeparture handDeparture;
        struct {
            u32 eventCopy : 9;
            u32 eventPlayer : 1;
            u32 eventSlot : 4;
            u32 valueBit14 : 1;
            u32 valueBit15 : 1;
            u32 : 1;
            u32 valueBit17 : 1;
            u32 valueBit18 : 1;
            u32 valueBits19_22 : 4;
            u32 : 9;
        };
        struct {
            u32 : 11;
            u32 valueBit11 : 1;
            u32 : 6;
            u32 valueBits18_19 : 2;
            u32 : 1;
            u32 valueBit21 : 1;
            u32 : 10;
        };
    };
} Ov020Effect;                      /* 0x18 bytes, also sent over the link */

/* Both write into the effect's targets: a chosen field slot, or a plain value. */
void Ov020_AddTarget(Ov020Effect *effect, int player, int slot);
void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);

/* Slot checks for immunity, targeting, destruction and equipping, respectively. */
int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);
int func_ov020_021c023c(Ov020Effect *card, int side, int slot, int check);

/* Build the list filter and record an off-field target. */
int func_ov020_0221e0b8(Ov020Effect *self);

void Ov020_ChangeEquipTarget(u16 equip, u16 target);
int Ov020_CountFittingSlots(Ov020Effect *effect);
int Ov020_CountFittingSlotsOf(Ov020Effect *effect, int player);
int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
void Ov020_FlipCardByEffect(const Ov020Effect *effect, int player, int slot, int checkFlip);
int Ov020_GetFittingSlots(void *effect);
/* The effect holds five targets. Further targets wrap around a shared buffer. */
u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
/* Return one if the completed selection was a target pick. */
int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);

#endif /* GAME_OV020_EFFECT_H_ */
