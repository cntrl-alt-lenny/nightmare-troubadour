#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    u16 unk6;
    u16 targets[4];
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
    int unk4a8;
} UnkState;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0x298];
    Ov020CardWord unk298[1];
    u8 pad29c[0x530];
} UnkPlayer;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern Unk_Player data_ov020_0228105c[];
extern UnkPlayer data_ov020_0228104c[];
extern Ov020CardWord data_ov020_0228072c[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsMonster(int id);
extern int Card_IsToken(int id);
extern int Card_IsRitualMonster(int id);
extern int Ov020_ReturnSlotsToDeck(Ov020Effect *effect, int mask);
extern void Ov020_QueueDeckShuffle(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_021ddb08(int player, u16 cardId);
extern int Ov020_IsCardVisible(int player, int area, int index);
extern void func_ov020_021dadcc(int player);
extern void func_ov020_021d4550(int player);
extern u32 Card_GetLevel(int id);
extern int func_ov020_021c9d80(int player, int cardId);
extern int Ov020_CountFreeMonsterZones(int player);
extern void func_ov020_021be670(Ov020CardWord *dst, const Ov020CardWord *src);
extern int func_0202af8c(int card);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern int Ov020_FindFreeMonsterZone(int player);
extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);
extern void func_ov020_021d4470(int player, u32 mask);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveMorphingJar2(Ov020EffectView *effect) {
    Ov020CardWord *card;
    int i;
    int j;
    int owner;
    u16 id;
    int side;

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        effect->targets[0] = 0;
        effect->targets[1] = 0;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 5; j++) {
                u16 id = func_ov020_021ca8b8(i, j)->card.id;

                if (Card_IsMonster(id) && !Card_IsToken(id) && !Card_IsRitualMonster(id)) {
                    effect->targets[func_ov020_021ca8b8(i, j)->card.player]++;
                }
            }
        }
        Ov020_ReturnSlotsToDeck((Ov020Effect *)effect, 0x1f001f);
        for (i = 0; i < 2; i++) {
            side = data_ov020_0228204c.unk9b0 ^ i;
            if (effect->targets[side] != 0) {
                Ov020_QueueDeckShuffle(side);
            }
        }
        return 0x7f;
    case 0x7f:
        data_ov020_02280274.unk4a4 = data_ov020_0228204c.unk9b0;
        effect->targets[2] = 0;
        effect->targets[3] = 0;
        data_ov020_02280274.unk4a8 = Ov020_CanSpecialSummon(0) | (Ov020_CanSpecialSummon(1) << 1);
        Ov020_BeginEventGroup();
        return 0x7e;
    case 0x7e:
        side = data_ov020_02280274.unk4a4;
        if (data_ov020_0228105c[side & 1].unk0 != 0 && effect->targets[side] != 0) {
            card = data_ov020_0228104c[side & 1].unk298;
            id = card->id;
            owner = card->player;
            func_ov020_021ddb08(side, id);
            if (!Ov020_IsCardVisible(side, 0xd, 0)) {
                func_ov020_021dadcc(side);
            }
            func_ov020_021d4550(side);
            if (Card_IsMonster(id)) {
                effect->targets[side]--;
                if ((int)Card_GetLevel(id) < 5 && func_ov020_021c9d80(side, id) &&
                    Ov020_CountFreeMonsterZones(owner) > 0 &&
                    ((data_ov020_02280274.unk4a8 >> owner) & 1)) {
                    func_ov020_021be670(data_ov020_0228072c, card);
                    return 0x7d;
                }
            }
            return 0x7c;
        }
        return 0x7b;
    case 0x7d:
        /* The cast keeps the address in one register. */
        card = (Ov020CardWord *)(void *)data_ov020_0228072c;
        owner = card->player;
        func_ov020_02241118(owner, card, func_0202af8c(card->id), 1, 0);
        effect->targets[owner + 2] |= 1 << Ov020_FindFreeMonsterZone(owner);
        return 0x7b;
    case 0x7c:
        Ov020_SendDeckTopToGrave(data_ov020_02280274.unk4a4, 1,
                                 data_ov020_02280274.unk4a4 != effect->player);
        /* fall through */
    case 0x7b:
        if (effect->targets[data_ov020_02280274.unk4a4] != 0) {
            return 0x7e;
        }
        data_ov020_02280274.unk4a4 = 1 - data_ov020_02280274.unk4a4;
        return data_ov020_02280274.unk4a4 != data_ov020_0228204c.unk9b0 ? 0x7e : 0x78;
    case 0x78:
        for (i = 0; i < 2; i++) {
            side = data_ov020_0228204c.unk9b0 ^ i;
            func_ov020_021d4470(side, effect->targets[side + 2]);
        }
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
