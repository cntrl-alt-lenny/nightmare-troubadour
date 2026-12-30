#include "game/ov020_effect.h"
#include "game/ov020_card_word.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020EffectView;

typedef struct {
    u8 pad0[0x414];
    u32 unk414[(0x7cc - 0x414) / 4];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int Ov020_CanActivateBattleLossOrStandbyRevival(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_021bdd4c(int player, int idx);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int unk2, int unk3, u32 unk4);

int Ov020_ResolveRevivalJam(Ov020EffectView *effect, Ov020EffectView *previous) {
    int index;

    if (effect->event != 2) {
        return 0;
    }
    if (Ov020_CanActivateBattleLossOrStandbyRevival((Ov020Effect *)effect, (Ov020Effect *)previous) == 0) {
        return 0;
    }
    index = func_ov020_021bdd4c(effect->player, effect->copy);
    func_ov020_02241118(effect->player, (Ov020CardWord *)(&data_ov020_0228104c[effect->player & 1].unk414[index]), 1, 1, (u32)0x20);
    return 0;
}
