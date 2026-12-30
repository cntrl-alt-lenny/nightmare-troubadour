#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4;
    u16 unk6;
    u16 targets[4];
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
    u8 pad4[0x14];
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0xa34];
    int selectedIndex;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
    int targetIndex;
} UnkState;

typedef int (*Ov020AiFilter)(int player, int area, int filter);

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern UnkPlayer data_ov020_0228104c[];
extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_ReturnSlotToHand(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021bdc34(int player, int copy);
extern int func_ov020_021bdbe4(int copy);
extern u32 Card_GetLevel(int id);
extern int Ov020_CanActivateSummonFromHandList(Ov020Effect *effect, Ov020Effect *context);
extern int func_ov020_021fbca4(int player, int area, int filter);
extern void func_ov020_0224dcf4(int player, int cardId, Ov020AiFilter filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c5a4(Ov020AiFilter filter);
extern int func_ov020_0222c4dc(void);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);

int Ov020_ResolveBeastSoulSwap(Ov020EffectView *effect, Ov020EffectView *context) {
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_IsTargetStillThere((Ov020Effect *)effect, 0, 0) != 0) {
            int target = Ov020_GetTargetSlot((Ov020Effect *)effect, 0);
            int player = target & 0xff;
            int slot = ((u16)target >> 8) & 0xff;

            if (Ov020_EffectStillFitsSlot((Ov020Effect *)effect, player, slot) != 0) {
                Unk_021ca8b8 *place = func_ov020_021ca8b8(player, slot);

                data_ov020_02280274.targetIndex =
                    func_ov020_021ca8b8(player, slot)->card.index * 2 + place->card.player;
                Ov020_ReturnSlotToHand((Ov020Effect *)effect, player, slot);
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        if (func_ov020_021bdc34(effect->player, data_ov020_02280274.targetIndex) < 0) {
            return 0;
        }
        effect->targets[2] = Card_GetLevel(func_ov020_021bdbe4(data_ov020_02280274.targetIndex));
        if (Ov020_CanActivateSummonFromHandList((Ov020Effect *)effect, (Ov020Effect *)context) != 0) {
            return 0x7d;
        }
        return 0;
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
        func_ov020_022410f8(effect->player,
            &data_ov020_0228104c[effect->player & 1].hand[data_ov020_0228204c.selectedIndex], 1,
            effect->id << 16);
        return 0;
    }
    return 0;
}
