#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6_0 : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWordView;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern Ov020_02280274 data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern void func_ov020_021d520c(int player, int handIndex);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int func_ov020_021b9e2c(void);
extern Ov020CardWord *Ov020_GetListCard(int index);

int Ov020_StartRopeOfLife(Ov020EffectView *effect) {
    int i;

    switch (data_ov020_02280274.startState) {
    case 0:
        if (data_ov020_02281058[effect->player & 1].unk0 == 0) {
            data_ov020_02280274.startState++;
            return 0;
        }
        func_ov020_021d520c(effect->player, 0);
        return 0;
    case 1:
        Ov020_CountListableCards(effect->player, effect->id, 0);
        for (i = 0; i < func_ov020_021b9e2c(); i++) {
            Ov020CardWordView *ownerCard = (Ov020CardWordView *)Ov020_GetListCard(i);
            Ov020CardWordView *indexCard = (Ov020CardWordView *)Ov020_GetListCard(i);

            effect->targets[i] = indexCard->index * 2 + ownerCard->player;
        }
        effect->unk6_0 = (u16)func_ov020_021b9e2c();
        break;
    }
    return 1;
}
