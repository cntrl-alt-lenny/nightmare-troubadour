#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 5;
    u16 unk4_5 : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u16 targets[6];
} Ov020EffectView;

typedef struct {
    u8 pad0[0x4ac];
    int unk4ac;
} UnkState;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u32 count;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x9b8];
    int unk9b8;
    u8 pad9bc[0xa04 - 0x9bc];
    int unka04;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_Player data_ov020_0228105c[];
extern Unk_0228204c data_ov020_0228204c;
extern UnkCount data_ov020_02281058[];
extern int gOv020_PlayerTypes[];

extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int exceptPosition);
extern int func_ov020_021beba8(Ov020EffectView *effect);
extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021f38d4(int player, int remaining, int excluded, int check, int kind);
extern int Ov020_FindFreeSpellZone(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountInGraveByExactId(int side, u32 id);
extern int func_ov020_021c45c8(int player, int cardId);
extern int func_ov020_021ed0c0(int id, int index);
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern void Ov020_RequestTributeChoice(int player, u16 excludedLocation, int options);
extern int Ov020_StartPayLifePoints(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern int Ov020_StartMarkOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern void Ov020_RequestSendHandAsCost(int player, int count, int monstersOnly, int spellsOnly);

int Ov020_StartChooseEffectAndPayCost(Ov020EffectView *effect, Ov020EffectView *previous) {
    int text = 0x103;
    u32 flags = 0;

    switch (data_ov020_02280274.unk4ac) {
    case 0:
        switch (effect->id) {
        case 0x1298:
            flags = 1;
            effect->targets[2] = 2;
            if (Ov020_CountFittingSlots((Ov020Effect *)effect) != 0) {
                flags |= 2;
            }
            break;
        case 0x14e0:
            flags = 1;
            if (Ov020_CountFittingSlots((Ov020Effect *)effect) != 0) {
                flags |= 2;
            }
            break;
        case 0x1581:
            effect->targets[2] = 2;
            flags = 1;
            if (Ov020_CountFittingSlots((Ov020Effect *)effect) != 0 &&
                Ov020_CountTributableMonstersExcept(effect->player, -1) != 0) {
                flags |= 2;
            }
            break;
        case 0x1599:
            text = 0x117;
            if (data_ov020_0228105c[effect->player & 1].unk0 != 0) {
                flags |= 1;
            }
            if (data_ov020_0228105c[(1 - effect->player) & 1].unk0 != 0) {
                flags |= 2;
            }
            break;
        case 0x15e7:
            flags = 3;
            break;
        case 0x15f1:
            if (func_ov020_021beba8(previous) != 0) {
                flags |= 1;
            }
            if (Ov020_CountActiveCards(0x1332) == 0 &&
                func_ov020_021f38d4(effect->player, 1, effect->unk4_5, 0, 1) != 0) {
                flags |= 2;
            }
            break;
        case 0x15f7:
            effect->targets[2] = 1;
            if (Ov020_FindFreeSpellZone(effect->player) >= 0 && Ov020_CountFittingSlots((Ov020Effect *)effect) != 0) {
                flags |= 1;
            }
            effect->targets[2] = 2;
            if (Ov020_CanSpecialSummon(effect->player) != 0 &&
                Ov020_CountFreeMonsterZones(effect->player) != 0 &&
                Ov020_CountFittingSlots((Ov020Effect *)effect) != 0) {
                flags |= 2;
            }
            break;
        case 0x1679:
            if (Ov020_CountInGraveByExactId(effect->player, 0x167a) != 0) {
                flags |= 1;
            }
            if (Ov020_CountInGraveByExactId(effect->player, 0x167b) != 0) {
                flags |= 2;
            }
            break;
        case 0x1776:
            flags = 1;
            if (Ov020_CountFittingSlots((Ov020Effect *)effect) != 0 &&
                data_ov020_0228105c[effect->player & 1].unk0 >= 2) {
                flags |= 2;
            }
            break;
        case 0x1841:
            if (data_ov020_0228105c[effect->player & 1].unk0 != 0 &&
                (data_ov020_0228204c.unk9b8 == 0 ||
                 func_ov020_021c45c8(1 - effect->player, 0x178b) == 0)) {
                flags |= 1;
            }
            if (data_ov020_02281058[(1 - effect->player) & 1].count != 0) {
                flags |= 2;
            }
            break;
        }
        if (flags == 0) {
            return -1;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            switch (effect->id) {
            case 0x1298:
                if (Ov020_CountFittingSlotsOf((Ov020Effect *)effect, 1 - effect->player) != 0) {
                    data_ov020_0228204c.unka04 = 1;
                } else {
                    data_ov020_0228204c.unka04 = 0;
                }
                break;
            case 0x14e0:
            case 0x1599:
            case 0x1679:
            case 0x1776:
                if (flags & 2) {
                    data_ov020_0228204c.unka04 = 1;
                } else {
                    data_ov020_0228204c.unka04 = 0;
                }
                break;
            default:
                if (flags & 1) {
                    data_ov020_0228204c.unka04 = 0;
                } else {
                    data_ov020_0228204c.unka04 = 1;
                }
                break;
            }
        } else {
            func_ov020_021b88fc(text, func_ov020_021ed0c0(effect->id, 0),
                                func_ov020_021ed0c0(effect->id, 1), 0, 0, flags);
        }
        data_ov020_02280274.unk4ac++;
        return 0;
    case 1:
        effect->targets[2] = data_ov020_0228204c.unka04 + 1;
        Ov020_RequestCardListChoice(1 - effect->player, effect->id, data_ov020_0228204c.unka04);
        data_ov020_02280274.unk4ac++;
        return 0;
    case 2:
        switch (effect->id) {
        case 0x1581:
            if (effect->targets[2] == 2) {
                Ov020_RequestTributeChoice(effect->player, 0xffff, 1);
            }
            break;
        case 0x1599:
            Ov020_StartPayLifePoints((Ov020Effect *)effect, (Ov020Effect *)previous);
            Ov020_StartMarkOncePerTurn((Ov020Effect *)effect, (Ov020Effect *)previous);
            break;
        case 0x15f1:
            if (effect->targets[2] == 2) {
                Ov020_RequestSendHandAsCost(effect->player, 1, 0, 1);
            }
            break;
        case 0x1679:
            Ov020_StartPayLifePoints((Ov020Effect *)effect, (Ov020Effect *)previous);
            break;
        }
        return 1;
    }
    return 0;
}
