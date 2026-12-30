#include "../game/ov020_summon.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"

extern u32 Ov020_FindCard(u32 copy);
extern int Ov020_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int func_ov020_021c7c78(int player);
extern void func_ov020_021d27b8(int player, Ov020CardWord *card, int opposing);

int Ov020_ResolveBookOfLife(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80: {
        u32 location = Ov020_FindCard(effect->targets[0]);
        int player = (u8)location;
        int area = (u8)((u16)location >> 8);
        int index = (u16)(location >> 16);

        if (area == 14 && Ov020_CanSpecialSummonFromGrave(effect->player, player, index) != 0) {
            Ov020_StartSpecialSummonAskPosition(effect->player, &gOv020_Duel.players[player & 1].grave[index], 1, 0x20);
        }
        return 0x7f;
    }
    case 0x7f:
        if (func_ov020_021c7c78(effect->player) != 0) {
            u32 location = Ov020_FindCard(effect->targets[1]);
            int area = (u8)((u16)location >> 8);

            if (area == 14) {
                int player = (u8)location;
                int index = (u16)(location >> 16);

                func_ov020_021d27b8(gOv020_Duel.players[player & 1].grave[index].player,
                        &gOv020_Duel.players[player & 1].grave[index],
                        effect->player != gOv020_Duel.players[player & 1].grave[index].player);
            }
        }
        return 0x7e;
    }
    return 0;
}
