#include "game/ov020_card_word.h"
#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 5;
    u16 unk4_5 : 8;
    u16 unk4_13 : 3;
} Ov020EffectView;

typedef struct {
    u8 pad0[0xa04];
    u32 unkA04;
} Unk_0228204c;

extern Ov020_02280274 data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov020_StartMarkOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int kind, int card, int filter);
extern Ov020CardWord *func_ov020_021b9a04(int index);
extern void func_ov020_021d4874(int player, Ov020CardWord *card, int opposing);

int Ov020_StartStrikeNinja(Ov020EffectView *effect, Ov020EffectView *previous) {
    int i;

    switch (data_ov020_02280274.startState) {
    case 0:
        Ov020_QueueAddPlayerEffect(effect->player, 0x16b8, 1, effect->unk4_5);
        Ov020_StartMarkOncePerTurn((Ov020Effect *)effect, (Ov020Effect *)previous);
        func_ov020_021b8a00(effect->player, 0x56);
        data_ov020_02280274.startState++;
        return 0;
    case 1:
        func_ov020_021b9ef0(effect->player, 8, effect->id, 0);
        data_ov020_02280274.startState++;
        return 0;
    case 2:
        for (i = 0; i < data_ov020_0228204c.unkA04; i++) {
            func_ov020_021d4874(effect->player, func_ov020_021b9a04(i + 1), 0);
        }
        return 1;
    }
    return 1;
}
