#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x158 - 0x10];
    Ov020CardWord unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7cc - 4];
} UnkCount;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    u32 unkA04;
    u8 padA08[0xa2c - 0xa08];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

typedef int (*Ov020SlotTest)(Ov020EffectView *effect, int player, int slot);
typedef int (*Ov020AiFilter)(int player, int area, int filter);

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern Unk_0228204c data_ov020_0228204c;
extern int gOv020_PlayerTypes[];
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c508(Ov020SlotTest test);
extern int func_ov020_0222c4dc(void);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern void func_ov020_0224dcf4(int player, int cardId, Ov020AiFilter filter);
extern void func_ov020_0222c5a4(Ov020AiFilter filter);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);
extern int Ov020_CountSlotsWhere(Ov020EffectView *effect, Ov020SlotTest test);
extern int Ov020_AskYesNo(int text);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_FitsSlotMagicalDimension(Ov020EffectView *effect, int player, int slot);
extern int func_ov020_021fbca4(int player, int area, int filter);
extern int Ov020_FitsSlotDestroyAllMonsters(Ov020EffectView *effect, int player, int slot);

int Ov020_ResolveMagicalDimension(Ov020EffectView *effect) {
    u32 i;
    u32 count;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountFittingSlots((Ov020Effect *)effect) == 0) {
            return 0;
        }
        count = data_ov020_02281058[effect->player & 1].unk0;
        for (i = 0; i < count; i++) {
            if (Ov020_CountListableCards(effect->player, effect->id, i) != 0) {
                return 0x7f;
            }
            count = data_ov020_0228104c[effect->player & 1].unkC;
        }
        return 0;
    case 0x7f:
        func_ov020_021b8a00(effect->player, 0x12);
        func_ov020_0222c508(Ov020_FitsSlotMagicalDimension);
        return 0x7e;
    case 0x7e:
        if (func_ov020_0222c4dc() == 0) {
            return 0x7f;
        }
        Ov020_TributeOwnSlot(data_ov020_0228204c.unkA2C,
                data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34);
        return 0x7d;
    case 0x7d:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224dcf4(effect->player, effect->id, func_ov020_021fbca4);
        } else {
            func_ov020_021b8a00(effect->player, 0x11e);
            func_ov020_0222c5a4(func_ov020_021fbca4);
        }
        return 0x7c;
    case 0x7c:
        if (func_ov020_0222c4dc() == 0) {
            return 0x7d;
        }
        data_ov020_02280274.unk4a4 = data_ov020_0228204c.unkA34;
        return 0x7b;
    case 0x7b:
        func_ov020_022410f8(effect->player,
                &data_ov020_0228104c[effect->player & 1].unk158[data_ov020_02280274.unk4a4], 1,
                effect->id << 16);
        return 0x7a;
    case 0x7a:
        if (Ov020_CountSlotsWhere(effect, Ov020_FitsSlotDestroyAllMonsters) == 0) {
            return 0;
        }
        Ov020_AskYesNo(0x68);
        return 0x79;
    case 0x79:
        if (data_ov020_0228204c.unkA04 == 0) {
            return 0;
        }
        func_ov020_0222c508(Ov020_FitsSlotDestroyAllMonsters);
        return 0x78;
    case 0x78:
        if (func_ov020_0222c4dc() == 0) {
            return 0x7a;
        }
        Ov020_DestroySlot((Ov020Effect *)effect, data_ov020_0228204c.unkA2C, data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34);
        return 0;
    }
    return 0;
}
