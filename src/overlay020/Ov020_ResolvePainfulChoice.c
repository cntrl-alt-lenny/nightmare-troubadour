#include "game/ov020_effect.h"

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
    u16 targets[5];
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef struct {
    u8 pad0[0x298];
    Unk_Card unk298[(0x7cc - 0x298) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
    u16 unk6e;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];
extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_CanActivateWithFiveListableCards(Ov020Effect *self, Ov020Effect *unused1);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern void func_ov020_021db984(int player);
extern void func_ov020_02238c94(int player, int effectId, const u16 *cards, int count);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void *Ov020_GetCardWordByCopy(int copy);
extern int func_ov020_021d46c0(int player, Unk_Card *card);
extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolvePainfulChoice(Ov020EffectView *effect, Ov020EffectView *previous) {
    char text[0x100];
    u16 cards[5];
    int i;

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (!Ov020_CanActivateWithFiveListableCards((Ov020Effect *)effect, (Ov020Effect *)previous)) {
            return 0;
        }
        func_ov020_021b8a00(effect->player, 0x2b);
        return 0x7f;
    case 0x7f:
        func_ov020_021b9ef0(effect->player, 0xb, effect->id, 0);
        return 0x7e;
    case 0x7e:
        func_ov020_021db984(effect->player);
        return 0x7d;
    case 0x7d:
        for (i = 0; i < 5; i++) {
            cards[i] = data_ov020_0228104c[effect->player & 1].unk298[i].id;
        }
        func_ov020_02238c94(1 - effect->player, effect->id, cards, 5);
        return 0x7c;
    case 0x7c:
        Ov020_FormatText(text, 0x108, Card_GetName(data_ov020_02282a4c.unk6c));
        func_ov020_021b8a00(effect->player, (int)text);
        return 0x7b;
    case 0x7b:
        func_ov020_021d46c0(effect->player, Ov020_GetCardWordByCopy(data_ov020_02282a4c.unk6e));
        return 0x7a;
    case 0x7a:
        Ov020_SendDeckTopToGrave(effect->player, 4, 0);
        return 0x64;
    case 0x64:
        Ov020_QueueDeckShuffle(effect->player);
        return 0x63;
    }
    return 0;
}
