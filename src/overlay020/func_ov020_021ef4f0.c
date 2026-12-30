#include "game/ov020_player.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    char pad0[0x9b8];
    int unk9b8;
    char pad9bc[0xa3c - 0x9bc];
    int unka3c;
} Unk_0228204c;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

extern Unk_0228204c data_ov020_0228204c;
extern Ov020DuelInfo gOv020_DuelInfo;

extern int Ov020_IsSlotProhibited(int player, int slot);
extern int Ov020_IsCardProhibited(int cardId, int copy);
extern int Card_IsNegationException12D3Or147E(int card);
extern int Card_GetFlipKind(int id);
extern int Ov020_CountActiveCards(int id);
extern u32 Card_GetType(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Card_IsMonster(int id);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int func_0202a074(int id);
extern int func_ov020_021c45c8(int player, int cardId);
extern int Ov020_IsCardActiveAt(int player, int slot, int id);
extern int func_ov020_021bce70(int player, int slot, int sourceId);

int func_ov020_021ef4f0(Ov020Effect *effect) {
    int player = effect->player ^ effect->swapPlayer;
    int flags;
    int i;
    int j;

    if (effect->slot <= 4) {
        if (Ov020_IsSlotProhibited(effect->player, effect->slot) != 0) {
            goto negated;
        }
    } else if (Ov020_IsCardProhibited(effect->id, effect->copy) != 0) {
        goto negated;
    }
    if (Card_IsNegationException12D3Or147E(effect->id) != 0) {
        return 0;
    }
    if (Card_GetFlipKind(effect->id) == 1 && Ov020_CountActiveCards(0x148e) != 0) {
        goto negated;
    }
    if (Card_GetType(effect->id) == 0x17 && Ov020_SlotHasEffect(0, 11, 0x188e) != 0) {
        goto negated;
    }
    if (Card_IsMonster(effect->id) == 0 || (effect->slot >= 5 && effect->slot <= 10)) {
        if (Ov020_SlotHasEffect(0, 11, 0x1407) != 0) {
            goto negated;
        }
        if (Ov020_SlotHasEffect(0, 11, 0x1684) != 0) {
            goto negated;
        }
        if (Ov020_SlotHasEffectValue(player, 11, 0x1679, 2) != 0) {
            goto negated;
        }
    } else if (Ov020_SlotHasEffectValue(player, 11, 0x1679, 1) != 0) {
        goto negated;
    }
    if ((effect->unk2_12 == 0 || effect->unk2_12 == 3) && data_ov020_0228204c.unk9b8 != 0) {
        flags = func_0202a074(effect->id);
        if ((flags & 1) && func_ov020_021c45c8(1 - player, 0x178b) != 0) {
            goto negated;
        }
        if ((flags & 2) && func_ov020_021c45c8(player, 0x178b) != 0) {
            goto negated;
        }
    }
    if (effect->slot <= 10 || effect->unk2_12 == 0) {
        if (Card_GetType(effect->id) == 0x17) {
            for (i = 0; i < 2; i++) {
                for (j = 0; j <= 4; j++) {
                    /* the result is not used in the original either */
                    Ov020_GetSlot(i, j);
                    if (Ov020_IsCardActiveAt(i, j, 0x1296) != 0) {
                        if (effect->player != i) {
                            goto negated;
                        }
                        if (func_ov020_021bce70(i, j, 0x12d3) == 0) {
                            goto negated;
                        }
                    }
                }
            }
            if (Ov020_SlotHasEffect(1 - effect->player, 11, 0x1840) != 0) {
                goto negated;
            }
        } else if (Card_IsMonster(effect->id) == 0 && (effect->slot >= 5 || effect->unk2_12 == 0)) {
            if (Ov020_CountActiveCards(0x15da) != 0) {
                goto negated;
            }
        }
    }
    if (effect->unk2_12 == 0 && effect->slot <= 10
        && func_ov020_021bce70(effect->player, effect->slot, 0x184a) != 0) {
        goto negated;
    }
    if ((effect->unk2_12 == 0 || effect->unk2_12 == 2) && Card_IsMonster(effect->id) == 0) {
        if (Ov020_SlotHasEffectValue(player, 11, 0x1664, effect->copy) != 0) {
            goto negated;
        }
        if (Ov020_SlotHasEffectValue(player, 11, 0x16dd, effect->id) != 0) {
            goto negated;
        }
    }
    return 0;

negated: /* All negation checks share this exit, including those inside the slot loops. */
    if (player == gOv020_DuelInfo.unk4) {
        data_ov020_0228204c.unka3c = 0x14;
    }
    return 1;
}
