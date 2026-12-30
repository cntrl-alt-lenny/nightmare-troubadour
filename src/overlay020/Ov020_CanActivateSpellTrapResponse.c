typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 unk2_12 : 2;
    u16 unk2_14 : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 unk4_5 : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u8 pad0[0xc];
    int unkc;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
    int unk9b4;
    int unk9b8;
} Unk_0228204c;

typedef struct {
    int unk0;
    u8 pad4[0x7cc - 4];
} UnkCount;

extern Unk_0228204c data_ov020_0228204c;
extern UnkCount data_ov020_02281058[];

extern int Card_IsNegationException12D3Or147E(int card);
extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern int Card_IsMonster(int id);
extern int Card_IsResponseTargetFor12DA(int id);
extern int Ov020_CanActivateWithDiscardCost(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_021bed84(Ov020Effect *effect);
extern int func_ov020_021beba8(Ov020Effect *effect);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6c50(int player, int slot);
extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021f38d4(int player, int remaining, int excluded, int check, int kind);
extern int Ov020_CountSpellCountersOf(int player);
extern int Ov020_GetSpellCounterCost(Ov020Effect *effect);
extern int func_ov020_021f3a44(int player, int count, int excludedCopy, int monstersOnly, int spellsOnly);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_CountHandExceptSource(Ov020Effect *effect, int player);

int Ov020_CanActivateSpellTrapResponse(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->slot > 10) {
        return 0;
    }
    if (previous->unk2_12 != 0) {
        return 0;
    }
    if (Card_IsNegationException12D3Or147E(previous->id) != 0) {
        return 0;
    }
    switch (effect->id) {
    case 0x12f5:
        if (previous->player == effect->player) {
            return 0;
        }
        return previous->id == 0x10f6;
    case 0x12f6:
        if (previous->player == effect->player) {
            return 0;
        }
        return previous->id == 0x12ea;
    case 0x12f7:
        if (previous->player == effect->player) {
            return 0;
        }
        return previous->id == 0x10f7;
    case 0x131c:
        if (previous->player == effect->player) {
            return 0;
        }
        return (previous->id == 0x1246) * 2;
    case 0x12fe:
    case 0x15fc:
    case 0x16a6:
        if (Card_GetType(previous->id) != 0x16) {
            return 0;
        }
        return Ov020_CanActivateWithDiscardCost(effect, previous);
    case 0x12ff:
        return Card_GetType(previous->id) == 0x17;
    case 0x1721:
        if (previous->player == effect->player) {
            return 0;
        }
        if (data_ov020_0228204c.unk9b8 != 3) {
            return 0;
        }
        return Card_GetType(previous->id) == 0x17;
    case 0x140d:
        if (previous->player == effect->player) {
            return 0;
        }
        return Card_GetType(previous->id) == 0x16;
    case 0x1470:
        if (previous->player == effect->player) {
            return 0;
        }
        if (Card_GetType(previous->id) != 0x16) {
            return 0;
        }
        if (func_ov020_021bed84(previous) == 0) {
            return 0;
        }
        return Ov020_CanActivateWithDiscardCost(effect, previous);
    case 0x148f:
        if (Card_GetType(previous->id) != 0x16) {
            return 0;
        }
        return func_ov020_021beba8(previous) != 0;
    case 0x153e:
        if (previous->unk4_13 == 1 && Card_IsMonster(previous->id) == 0) {
            int target = Ov020_GetTargetSlot(previous, 0);
            int player = (u8)target;
            int slot = (u8)((u16)target >> 8);

            if (func_ov020_021ca8b8(player, slot)->unkc != 0 && func_ov020_021c6c50(player, slot) == 2) {
                return 1;
            }
        }
        return 0;
    case 0x1541:
        return func_ov020_021bed84(previous);
    case 0x15f1:
        if (Card_GetType(previous->id) != 0x16) {
            return 0;
        }
        if (func_ov020_021beba8(previous) != 0) {
            return 1;
        }
        if (Ov020_CountActiveCards(0x1332) == 0 &&
            func_ov020_021f38d4(effect->player, 1, effect->unk4_5, 0, 1) != 0) {
            return 1;
        }
        return 0;
    case 0x162a:
        return previous->id == 0x12ec;
    case 0x1634:
        if (Card_GetType(previous->id) != 0x16) {
            return 0;
        }
        return Ov020_CountSpellCountersOf(effect->player) >= Ov020_GetSpellCounterCost(effect);
    case 0x16dd:
        if (Card_GetType(previous->id) != 0x16) {
            return 0;
        }
        return func_ov020_021f3a44(effect->player, 1, effect->unk4_5, 0, 1) != 0;
    case 0x176b:
        if (Card_GetType(previous->id) != 0x16) {
            return 0;
        }
        return Card_GetIcon(previous->id) == 3;
    case 0x18dd:
        if (previous->player == effect->player) {
            return 0;
        }
        if (Card_GetType(previous->id) != 0x16) {
            return 0;
        }
        return Card_GetIcon(previous->id) == 4;
    case 0x18de:
        if (previous->player == effect->player) {
            return 0;
        }
        if (Card_GetType(previous->id) != 0x17) {
            return 0;
        }
        return Card_GetIcon(previous->id) == 4;
    case 0x148c:
        if (data_ov020_0228204c.unk9b0 == 1 - (effect->player ^ effect->unk2_14) &&
            (previous->player ^ previous->unk2_14) != (effect->player ^ effect->unk2_14) &&
            Card_GetType(previous->id) == 0x16) {
            return Ov020_CanTribute(effect->player ^ effect->unk2_14, effect->player, effect->slot);
        }
        return 0;
    case 0x12da:
        if (Card_IsResponseTargetFor12DA(previous->id) == 0) {
            return 0;
        }
        switch (previous->id) {
        case 0x12fa:
            if (data_ov020_02281058[(1 - effect->player) & 1].unk0 == 0) {
                return 0;
            }
            break;
        case 0x12f0:
        case 0x1324:
        case 0x1325:
        case 0x132b:
            if (Ov020_CountHandExceptSource(effect, effect->player) == 0) {
                return 0;
            }
            break;
        }
        return 1;
    }
    return 0;
}
