#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6;
    u16 targets[5];
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    int unkA04;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_021bc3bc(int player, int slot, int effectId);
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern void Ov020_BeginEventGroup(void);
extern void Ov020_EndEventGroup(void);
extern int Ov020_CountFreeMonsterZones(int player);
extern Ov020CardWord *func_ov020_021b9a04(int order);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);
extern int func_ov020_021bde6c(int player, int copy);
extern void Ov020_DestroyDeckCard(int player, int index, int opposing);
extern void func_ov020_02238da8(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveHumanWaveTactics(Ov020EffectView *effect, Ov020EffectView *context) {
    int count = func_ov020_021bc3bc(effect->player, 0xb, effect->id);
    Ov020CardWord *card;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CanActivateSpecialSummonWithFreeZone((Ov020Effect *)effect, (Ov020Effect *)context) == 0) {
            return 0;
        }
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            func_ov020_021b8a00(effect->player, 0xd);
            return 0x64;
        }
        func_ov020_021b8a00(effect->player, 0x30);
        return 0x7f;
    case 0x7f:
        if (count >= 0x20) {
            count = 0x20;
        }
        func_ov020_021b9ef0(effect->player, count + 6, effect->id, 0);
        return 0x7e;
    case 0x7e:
        data_ov020_02280274.unk4a4 = 0;
        effect->targets[0] = data_ov020_0228204c.unkA04;
        Ov020_BeginEventGroup();
        return 0x7d;
    case 0x7d:
        if (data_ov020_02280274.unk4a4 < effect->targets[0]) {
            if (Ov020_CountFreeMonsterZones(effect->player) != 0) {
                func_ov020_022410f8(effect->player, func_ov020_021b9a04(data_ov020_02280274.unk4a4 + 1), 1,
                                    effect->id << 16);
            } else {
                card = func_ov020_021b9a04(data_ov020_02280274.unk4a4 + 1);
                Ov020_DestroyDeckCard(effect->player,
                                      func_ov020_021bde6c(effect->player,
                                                          func_ov020_021b9a04(data_ov020_02280274.unk4a4 + 1)->copyHigh * 2 +
                                                              card->copyLow),
                                      0);
            }
            data_ov020_02280274.unk4a4++;
            return 0x7d;
        }
        Ov020_EndEventGroup();
        return effect->targets[0] < count ? 0x64 : 0x63;
    case 0x64:
        func_ov020_02238da8(1 - effect->player);
        return 0x63;
    case 0x63:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
