#include "game/ov020_chain_state.h"
#include "game/ov020_list_entries.h"
#include "game/ov020_player.h"

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void Ov020_RequestShowOtherDeck(int player);
extern void Ov020_QueueDeckShuffle(int player);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

int Ov020_ResolveDarkMagicCurtain(Ov020Effect *effect) {
    if (!effect->effectNegated) {
        switch (gOv020_Chain.resolveResult) {
        case 0x80:
            if (Ov020_CanSpecialSummon(effect->player) == 0) {
                return 0;
            }
            if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
                return 0;
            }
            if ((Ov020_GetSlot(effect->player, 11)->flags >> 16) & 1) {
                return 0;
            }
            if (Ov020_CountListableCards(effect->player, effect->id, 0) != 0) {
                return 0x7f;
            }
            Ov020_ShowPrompt(effect->player, 13);
            return 0x7e;
        case 0x7f:
            Ov020_StartSpecialSummonAskPosition(effect->player, gOv020_CardListCards, 1, 0);
            return 0x7d;
        case 0x7e:
            Ov020_RequestShowOtherDeck(1 - effect->player);
            return 0x7d;
        case 0x7d:
            Ov020_QueueDeckShuffle(effect->player);
            return 0x7c;
        }
    }
    Ov020_QueueSetPlayerFlag(effect->player, 0x14, 1);
    Ov020_QueueSetPlayerFlag(effect->player, 0x15, 1);
    return 0;
}
