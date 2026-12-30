#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    u16 unk6;
    u16 targets[5];
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_e : 8;
    u32 index : 7;
    u32 unk0_1d : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x158 - 0x10];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
    int targetIndex;
    int unk4a8;
} UnkState;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
    u16 unk6e;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_ReturnSlotsToHand(Ov020Effect *effect, int mask);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsMonster(int id);
extern int Card_IsToken(int id);
extern int Card_IsRitualMonster(int id);
extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_BeginEventGroup(void);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void func_ov020_02238d8c(int player, int effectId);
extern void func_ov020_02238e58(int player, int effectId);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern int Ov020_FindFreeMonsterZone(int player);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern void func_ov020_021d4470(int player, u32 mask);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveMajorRiot(Ov020EffectView *effect) {
    int player = data_ov020_0228204c.turnPlayer ^ data_ov020_02280274.targetIndex;
    int i, j, mask, id;
    u32 handIndex;

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (effect->effectNegated) {
            return 0;
        }
        effect->targets[0] = effect->targets[1] = 0;
        effect->targets[2] = effect->targets[3] = 0;
        mask = Ov020_ReturnSlotsToHand((Ov020Effect *)effect, 0x1f001f);
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 5; j++) {
                if (mask & (1 << (j + i * 16))) {
                    id = func_ov020_021ca8b8(i, j)->card.id;
                    if (Card_IsMonster(id) != 0 && Card_IsToken(id) == 0 && Card_IsRitualMonster(id) == 0) {
                        effect->targets[func_ov020_021ca8b8(i, j)->card.player]++;
                    }
                }
            }
        }
        return 0x7f;
    case 0x7f:
        data_ov020_02280274.targetIndex = 0;
        data_ov020_02280274.unk4a8 = Ov020_CanSpecialSummon(0) | (Ov020_CanSpecialSummon(1) << 1);
        Ov020_BeginEventGroup();
        return 0x7e;
    case 0x7e:
        if (effect->targets[player] != 0 && Ov020_CountFreeMonsterZones(player) != 0 &&
                ((data_ov020_02280274.unk4a8 >> player) & 1)) {
            handIndex = 0;
            if (handIndex < data_ov020_02281058[player & 1].unk0) {
                do {
                    if (Ov020_CountListableCards(player, effect->id, handIndex) != 0) {
                        return 0x7d;
                    }
                } while (++handIndex < data_ov020_0228104c[player & 1].unkC);
            }
            Ov020_QueueSetHandOpen(player, 1);
            return 0x79;
        }
        return 0x78;
    case 0x7d:
        func_ov020_02238d8c(player, effect->id);
        return 0x7c;
    case 0x7c:
        handIndex = 0;
        if (handIndex < data_ov020_02281058[player & 1].unk0) {
            do {
                if (Ov020_CountListableCards(player, effect->id, handIndex) != 0) {
                    func_ov020_02238e58(player, effect->id);
                    return 0x7b;
                }
            } while (++handIndex < data_ov020_0228104c[player & 1].unkC);
        }
        Ov020_QueueSetHandOpen(player, 1);
        return 0x79;
    case 0x7b:
        func_ov020_02241118(player, &data_ov020_0228104c[player & 1].hand[data_ov020_02282a4c.unk6c], 0, 1, 0);
        effect->targets[player + 2] |= 1 << Ov020_FindFreeMonsterZone(player);
        effect->targets[player]--;
        return effect->targets[player] != 0 ? 0x7c : 0x78;
    case 0x79:
        Ov020_RequestCardListChoice(1 - player, effect->id, 1);
        return 0x78;
    case 0x78:
        Ov020_QueueSetHandOpen(player, 0);
        data_ov020_02280274.targetIndex++;
        return data_ov020_02280274.targetIndex < 2 ? 0x7e : 0x77;
    case 0x77:
        for (i = 0; i < 2; i++) {
            player = data_ov020_0228204c.turnPlayer ^ i;
            func_ov020_021d4470(player, effect->targets[player + 2]);
        }
        Ov020_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
