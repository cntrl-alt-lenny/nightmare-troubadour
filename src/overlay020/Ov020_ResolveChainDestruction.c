#include "game/ov020_card_word.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    u16 unk6;
    u16 unk8_0 : 5;
    u16 unk8_5 : 8;
    u16 unk8_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWordView;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWordView unk158[80];
    Ov020CardWordView unk298[80];
    Ov020CardWordView unk3d8[1];
    u8 pad3dc[0x3f0];
} UnkPlayer;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern UnkCount data_ov020_0228105c[];
extern UnkCount data_ov020_02281064[];

extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int func_ov020_021bdbe4(int copy);
extern int Card_HasSameName(int first, int second);
extern void Ov020_DestroyDeckCard(int player, int index, int opposing);
extern void Ov020_DestroyExtraDeckCard(int player, int index, int opposing);
extern int Card_IsRitualMonster(int id);
extern void Ov020_QueueWait(int threshold);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveChainDestruction(Ov020Effect *effect) {
    int player = (u8)Ov020_GetTargetSlot(effect, 0);
    int cardId = func_ov020_021bdbe4(effect->unk8_5);
    int i;

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
    case 0x7f:
        for (i = data_ov020_02281058[player & 1].unk0 - 1; i >= 0; i--) {
            if (Card_HasSameName(data_ov020_0228104c[player & 1].unk158[i].id, cardId)) {
                Ov020_DestroyHandCard(player, i, Ov020_GetCardWord(player, 0xb, i), player != effect->player);
            }
        }
        return 0x7e;
    case 0x7e:
        for (i = data_ov020_0228105c[player & 1].unk0 - 1; i >= 0; i--) {
            if (Card_HasSameName(data_ov020_0228104c[player & 1].unk298[i].id, cardId)) {
                Ov020_DestroyDeckCard(player, i, player != effect->player);
            }
        }
        for (i = data_ov020_02281064[player & 1].unk0 - 1; i >= 0; i--) {
            if (Card_HasSameName(data_ov020_0228104c[player & 1].unk3d8[i].id, cardId)) {
                Ov020_DestroyExtraDeckCard(player, i, player != effect->player);
            }
        }
        return 0x7d;
    case 0x7d:
        if (!Card_IsRitualMonster(cardId)) {
            Ov020_QueueWait(15);
            Ov020_QueueDeckShuffle(player);
        }
        return 0x78;
    }
    return 0;
}
