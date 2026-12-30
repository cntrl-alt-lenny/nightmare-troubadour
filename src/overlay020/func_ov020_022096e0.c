#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x158 - 0x10];
    UnkCard unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

extern Ov020_02280274 data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern int gOv020_PlayerTypes[];
extern Ov020DuelView data_ov020_0228204c;

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int func_ov020_021fbca4(int player, int slot, int index);
extern void func_ov020_0224dcf4(int player, int id, int (*filter)(int player, int slot, int index));
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern int func_ov020_0222c4dc(void);
extern void func_ov020_022410f8(int player, UnkCard *card, int arg2, u32 arg3);

int func_ov020_022096e0(Ov020Effect *effect, Ov020Effect *previous) {
    int player = effect->player ^ effect->swapPlayer;
    int i;
    int flag;

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
            return 0;
        }
        i = 0;
        if (i < data_ov020_02281058[player & 1].unk0) {
            do {
                if (Ov020_CountListableCards(player, effect->id, i) != 0) {
                    return 0x7f;
                }
                i++;
            } while (i < data_ov020_0228104c[player & 1].unkC);
        }
        return 0;
    case 0x7f:
        if (gOv020_PlayerTypes[player] == 1) {
            func_ov020_0224dcf4(effect->player, effect->id, func_ov020_021fbca4);
        } else {
            func_ov020_021b8a00(player, 0x11e);
            func_ov020_0222c5a4(func_ov020_021fbca4);
        }
        return 0x7e;
    case 0x7e:
        if (func_ov020_0222c4dc() == 0) {
            return 0x7f;
        }
        data_ov020_02280274.targetIndex = data_ov020_0228204c.selectedIndex;
        return 0x7d;
    case 0x7d:
        flag = 0;
        if (effect->id == 0x165b) {
            flag = 1;
        }
        func_ov020_022410f8(player, &data_ov020_0228104c[player & 1].unk158[data_ov020_02280274.targetIndex], 1,
                            (u16)flag | (effect->id << 16));
        return 0;
    }
    return 0;
}
