#include "game/ov020_player.h"
#include "game/ov020_prediction.h"

typedef unsigned int u32;

extern void func_ov020_0224922c(int player);
extern int func_ov020_02248ff0(int player);
extern void func_ov020_02249314(Ov020Slot (*backup)[5], int player);

int func_ov020_02248fa8(int player) {
    Ov020Slot backup[2][5];
    int damage;

    Ov020_AiSaveMonsterRows(backup, player);
    func_ov020_0224922c(player);
    damage = func_ov020_02248ff0(player);
    func_ov020_02249314(backup, player);
    return damage;
}
