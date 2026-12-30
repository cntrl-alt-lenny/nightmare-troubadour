#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 category : 2;
    u16 unk2_e : 2;
    u8 pad4[4];
    u16 targets[1];
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_e : 8;
    u32 index : 7;
    u32 unk0_1d : 3;
} Unk_Card;

typedef struct {
    u8 pad0[0xc];
    int handCount;
    u8 pad10[0x148];
    Unk_Card hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    UnkPlayer players[2];
    u32 flags;
} Unk_0228104c;

typedef struct {
    u8 pad0[0xa04];
    int dialogResult;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
    int targetIndex;
} UnkState;

extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern Unk_0228104c data_ov020_0228104c;

extern int Ov020_RunCanActivateTest(Ov020Effect *effect, Ov020Effect *context);
extern void func_ov020_02238e94(int player, int value);
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern void func_ov020_021daea0(int player, int copy);
extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern void Ov020_DealEffectDamage(Ov020EffectView *effect, int side, int amount);

int Ov020_ResolveOminousFortunetelling(Ov020EffectView *effect, Ov020EffectView *context) {
    int result;
    int id;
    Unk_Card *card;

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_RunCanActivateTest((Ov020Effect *)effect, (Ov020Effect *)context) == 0) {
            return 0;
        }
        func_ov020_02238e94(1 - effect->player, 0);
        return 0x7f;
    case 0x7f:
        data_ov020_02280274.targetIndex = data_ov020_02282a4c.unk6c;
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = 0;
        } else {
            func_ov020_021b88fc(0x104, 0x1b8, 0x1b9, 0x1ba, 0, 0xf);
        }
        return 0x7e;
    case 0x7e:
        effect->targets[0] = data_ov020_0228204c.dialogResult;
        Ov020_RequestCardListChoice(1 - effect->player, effect->id, data_ov020_0228204c.dialogResult);
        return 0x7d;
    case 0x7d:
        card = &data_ov020_0228104c.players[(1 - effect->player) & 1].hand[data_ov020_02280274.targetIndex];
        func_ov020_021daea0(1 - effect->player, card->index * 2 + card->player);
        id = data_ov020_0228104c.players[(1 - effect->player) & 1].hand[data_ov020_02280274.targetIndex].id;
        result = 0;
        switch (effect->targets[0]) {
        case 0:
            result = Card_IsMonster(id);
            break;
        case 1:
            result = Card_GetType(id) == 0x16;
            break;
        case 2:
            result = Card_GetType(id) == 0x17;
            break;
        }
        if (result) {
            Ov020_DealEffectDamage(effect, 1 - effect->player, 700);
        }
        return 0;
    }
    return 0;
}
