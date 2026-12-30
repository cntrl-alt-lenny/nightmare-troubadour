#include "../game/ov020_player.h"
#include "../game/ov020_prediction.h"

typedef unsigned int u32;

extern void func_ov020_02246e44(int player);
extern int func_ov020_02246c08(int player);
extern void func_ov020_02246f2c(Ov020Slot (*backup)[5], int player);

int func_ov020_02246bc0(int player) {
    Ov020Slot backup[2][5];
    int damage;

    Ov020_AiSaveMonsterRows(backup, player);
    func_ov020_02246e44(player);
    damage = func_ov020_02246c08(player);
    func_ov020_02246f2c(backup, player);
    return damage;
}
