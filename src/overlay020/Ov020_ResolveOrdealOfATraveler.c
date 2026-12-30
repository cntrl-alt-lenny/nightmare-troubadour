#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWord hand[1];
    u8 pad15C[0x670];
} UnkPlayer;

typedef struct {
    u32 count;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
    int unk4A4;
} UnkState;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

typedef struct {
    int player;
    int other;
    u8 pad8[0x14];
    int slot;
    int otherSlot;
} Ov020Battle;

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern Unk_02282a4c data_ov020_02282a4c;
extern UnkPlayer data_ov020_0228104c[];
extern Ov020Battle gOv020_Battle;

extern void func_ov020_02238e94(int player, int value);
extern void func_ov020_02238d8c(int player, int effectId);
extern const char *func_ov020_021ed0c0(int id, int index);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_021b8a00(int player, const char *text);
extern void func_ov020_021daea0(int player, int copy);
extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern int Ov020_ReturnSlotToHand(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveOrdealOfATraveler(Ov020EffectView *effect) {
    char text[0x100];

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (data_ov020_02281058[effect->player & 1].count == 0) {
            return 0;
        }
        func_ov020_02238e94(effect->player, 0);
        return 0x7f;
    case 0x7f:
        data_ov020_02280274.unk4A4 = data_ov020_02282a4c.unk6c;
        func_ov020_02238d8c(1 - effect->player, effect->id);
        return 0x7e;
    case 0x7e:
        Ov020_FormatText(text, 0x108, func_ov020_021ed0c0(effect->id, data_ov020_02282a4c.unk6c));
        func_ov020_021b8a00(effect->player, text);
        return 0x7d;
    case 0x7d: {
        int id;
        int matches;

        func_ov020_021daea0(effect->player,
                data_ov020_0228104c[effect->player & 1].hand[data_ov020_02280274.unk4A4].index * 2
                + data_ov020_0228104c[effect->player & 1].hand[data_ov020_02280274.unk4A4].player);
        id = data_ov020_0228104c[effect->player & 1].hand[data_ov020_02280274.unk4A4].id;
        matches = 0;
        switch (data_ov020_02282a4c.unk6c) {
        case 0:
            matches = Card_IsMonster(id);
            break;
        case 1:
            matches = Card_GetType(id) == 0x16;
            break;
        case 2:
            matches = Card_GetType(id) == 0x17;
            break;
        }
        if (!matches) {
            Ov020_ReturnSlotToHand((Ov020Effect *)effect, gOv020_Battle.player, gOv020_Battle.slot);
        }
        return 0;
    }
    }
    return 0;
}
