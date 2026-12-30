#include "../game/ov020_prediction.h"
#include "../game/ov020_core.h"
#include "../game/ov020_player.h"

extern int func_ov020_02246d80(int player, int id, int position, int tributeCount, u16 *tributes);
extern int Ov020_GetSlotDefense(int player, int slot);
extern u32 Card_GetAttribute(int id);
extern u32 Card_GetLevel(int id);
extern u32 Card_GetType(int id);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern void func_ov020_02246f2c(Ov020Slot (*backup)[5], int player);

void func_ov020_022467d0(int player, int id, int tributeCount, u16 *tributes, Ov020CardStats *stats) {
    Ov020Slot backup[2][5];
    int slot;

    Ov020_AiSaveMonsterRows(backup, player);
    slot = func_ov020_02246d80(player, id, 0, tributeCount, tributes);
    if (slot >= 0) {
        Ov020_ComputeCardStats(player, slot, stats);
        Ov020_GetSlot(player, slot)->battlePosition = 1;
        stats->values[5] = Ov020_GetSlotDefense(player, slot);
    } else {
        stats->values[0] = id;
        stats->values[2] = Card_GetAttribute(id);
        stats->values[3] = Card_GetLevel(id);
        stats->values[1] = Card_GetType(id);
        stats->values[4] = Card_GetAttack(id);
        stats->values[5] = Card_GetDefence(id);
    }
    func_ov020_02246f2c(backup, player);
}
