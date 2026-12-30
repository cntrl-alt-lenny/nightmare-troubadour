#include "game/ov020_player.h"

extern void Ov020_AiSaveMonsterRows(Ov020Slot (*backup)[5], int player);
extern int func_ov020_02249168(int player, int id, int position, int tributeCount, u16 *tributes);
extern void Ov020_ComputeCardStats(int player, int slot, int *stats);
extern int Ov020_GetSlotDefense(int player, int slot);
extern u32 Card_GetAttribute(int id);
extern u32 Card_GetLevel(int id);
extern u32 Card_GetType(int id);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern void func_ov020_02249314(Ov020Slot (*backup)[5], int player);

void func_ov020_02248bb8(int player, int id, int tributeCount, u16 *tributes, int *stats) {
    Ov020Slot backup[2][5];
    int slot;

    Ov020_AiSaveMonsterRows(backup, player);
    slot = func_ov020_02249168(player, id, 0, tributeCount, tributes);
    if (slot >= 0) {
        Ov020_ComputeCardStats(player, slot, stats);
        Ov020_GetSlot(player, slot)->battlePosition = 1;
        stats[5] = Ov020_GetSlotDefense(player, slot);
    } else {
        stats[0] = id;
        stats[2] = Card_GetAttribute(id);
        stats[3] = Card_GetLevel(id);
        stats[1] = Card_GetType(id);
        stats[4] = Card_GetAttack(id);
        stats[5] = Card_GetDefence(id);
    }
    func_ov020_02249314(backup, player);
}
