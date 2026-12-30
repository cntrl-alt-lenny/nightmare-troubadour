#include "../game/ov020_player.h"
#include "../game/ov020_prediction.h"

typedef unsigned int u32;

extern void func_ov020_022470cc(int player);
extern int func_ov020_02246e90(int player);
extern void func_ov020_022471b4(Ov020Slot (*backup)[5], int player);

int func_ov020_02246e48(int player) {
    Ov020Slot backup[2][5];
    int damage;

    Ov020_AiSaveMonsterRows(backup, player);
    func_ov020_022470cc(player);
    damage = func_ov020_02246e90(player);
    func_ov020_022471b4(backup, player);
    return damage;
}
