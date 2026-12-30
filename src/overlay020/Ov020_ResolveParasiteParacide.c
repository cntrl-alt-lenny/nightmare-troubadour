#include "game/ov020_card_word.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWordView;

typedef struct {
    u32 unk0 : 13;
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
    char pad0[0x158];
    Ov020CardWordView hand[1];
    char pad15C[0x670];
} UnkPlayer;

typedef struct {
    char pad0[0x4a0];
    int resolveResult;
    int unk4A4;
    int unk4A8;
} UnkState;

extern UnkState data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int func_ov020_021d7714(Ov020Effect *effect, int player, int slot);
extern void Ov020_QueueDeckShuffle(int player);
extern int func_ov020_021bdc34(int player, int copy);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_FindFreeMonsterZone(int player);
extern void func_ov020_02241118(int player, Ov020CardWordView *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);

int Ov020_ResolveParasiteParacide(Ov020Effect *effect) {
    int handIndex;
    int freeSlot;
    Ov020CardWordView *card;

    if (effect->category != 2) {
        if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->index * 2
                + func_ov020_021ca8b8(effect->player, effect->slot)->player) {
            return 0;
        }
        if (func_ov020_021ca8b8(effect->player, effect->slot)->unkC == 0) {
            return 0;
        }
        Ov020_QueueAddPlayerEffect(1 - effect->player, effect->id, 5, effect->copy);
        func_ov020_021d7714(effect, effect->player, effect->slot);
        Ov020_QueueDeckShuffle(1 - effect->player);
    } else {
        switch (data_ov020_02280274.resolveResult) {
        case 0x80:
            handIndex = func_ov020_021bdc34(effect->player, effect->copy);
            if (handIndex >= 0) {
                if (Ov020_CountFreeMonsterZones(effect->player) == 0
                        || Ov020_CanSpecialSummon(effect->player) == 0) {
                    Ov020_DestroyHandCard(effect->player, handIndex, (const Ov020CardWord *)(&data_ov020_0228104c[effect->player & 1].hand[handIndex]), 0);
                    return 0;
                }
                data_ov020_02280274.unk4A4 = handIndex;
                return 0x7f;
            }
            return 0;
        case 0x7f:
            freeSlot = Ov020_FindFreeMonsterZone(effect->player);
            card = &data_ov020_0228104c[effect->player & 1].hand[data_ov020_02280274.unk4A4];
            data_ov020_02280274.unk4A8 = freeSlot;
            func_ov020_02241118(effect->player, card, 1, 1, 1);
            return 0x7e;
        case 0x7e:
            Ov020_QueueAddSlotEffect(effect->player, data_ov020_02280274.unk4A8, effect->id, 5,
                    effect->player);
            Ov020_DealEffectDamage(effect, effect->player, 1000);
            return 0;
        }
    }
    return 0;
}
