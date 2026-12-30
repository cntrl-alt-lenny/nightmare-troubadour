#include "game/ov020_card_word.h"
#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    u8 pad0[0x414];
    Ov020CardWord unk414[(0x7cc - 0x414) / 4];
} UnkPlayer;

extern Ov020DuelView data_ov020_0228204c;
extern Ov020_02280274 data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];
extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_BeginEventGroup(void);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021bdd4c(int player, int idx);
extern int func_ov020_021c5168(int player, int gravePlayer, int graveIndex);
extern int func_0202af8c(int card);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveReviveForBothPlayers(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = data_ov020_0228204c.turnPlayer ^ data_ov020_02280274.targetIndex;
    int canSummon;
    int graveIndex;
    Ov020CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        data_ov020_02280274.targetIndex = 0;
        canSummon = Ov020_CanSpecialSummon(0);
        data_ov020_02280274.unk4a8 = canSummon | (Ov020_CanSpecialSummon(1) << 1);
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (Ov020_CountFreeMonsterZones(player) != 0 &&
                ((data_ov020_02280274.unk4a8 >> player) & 1) && effect->targets[player] != 0) {
            graveIndex = func_ov020_021bdd4c(player, effect->targets[player]);
            if (graveIndex >= 0 && func_ov020_021c5168(player, player, graveIndex) != 0) {
                card = &data_ov020_0228104c[player & 1].unk414[graveIndex];
                switch (effect->id) {
                case 0x133b:
                    func_ov020_022410f8(player, card, func_0202af8c(card->id) != 0, 0x20);
                    break;
                case 0x1365:
                    func_ov020_02241118(player, card, 0, 1, 0x20);
                    break;
                }
            }
        }
        return 0x7e;
    case 0x7e:
        data_ov020_02280274.targetIndex++;
        return data_ov020_02280274.targetIndex >= 2 ? 0x64 : 0x7f;
    case 0x64:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
