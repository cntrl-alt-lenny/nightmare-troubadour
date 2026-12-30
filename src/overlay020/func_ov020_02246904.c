typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern unsigned int Ov020_AiGetTributeMask(int player, int forSummon);
extern int Ov020_AiPickPreferredTributeFromMask(int player, int unused, u32 mask);
extern int Ov020_AiPickFallbackTributeFromMask(int player, int forSummon, u32 mask);
extern void Ov020_ComputeCardStats(int player, int slot, int *stats);
extern int Card_GetAttack(int id);

int func_ov020_02246904(int player, int cardId, int mode, int chosenCount, u16 *chosen) {
    int stats[7];
    int forSummon = mode == 0;
    u32 mask = Ov020_AiGetTributeMask(player, forSummon);
    int i;
    int candidate;

    for (i = 0; i < chosenCount; i++) {
        int packed = chosen[i];
        mask &= ~(1u << ((u8)(packed >> 8) + (u8)packed * 16));
    }
    candidate = Ov020_AiPickPreferredTributeFromMask(player, forSummon, mask);
    if (candidate != -1) {
        return candidate;
    }
    candidate = Ov020_AiPickFallbackTributeFromMask(player, forSummon, mask);
    if (candidate != -1) {
        Ov020_ComputeCardStats((u8)candidate, (u8)((u16)candidate >> 8), stats);
        if (stats[3] < 6) {
            if (Card_GetAttack(cardId) > stats[4]) {
                return candidate;
            }
        }
    }
    return -1;
}
