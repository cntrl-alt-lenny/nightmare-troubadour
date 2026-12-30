#include "../game/ov020_player.h"

extern int data_ov020_0227d49c[];

extern int func_ov020_02246e48(int player);
extern int func_ov020_02245a0c(int player, int slot);
extern int func_ov020_021c06ec(int player, int slot);
extern int func_ov020_021c7e30(int player);
extern int Card_IsToon(int id);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_HasFaceUpToonWorld(int player);
extern void func_ov020_0223f0ec(int player, int slot);
extern int func_ov020_021c23f8(int cardId, int player, int slot);
extern int func_ov020_021c4ba4(int player, int slot);
extern int func_ov020_021d39e8(int a, int b, int c, int d, int e);

int func_ov020_02253504(int player, int slot, int ignoreAttackScores) {
    int position = -1;

    if (ignoreAttackScores == 0) {
        func_ov020_02246e48(player);
        position = -(data_ov020_0227d49c[slot] == 0);
    }
    if (position == -1) {
        position = func_ov020_02245a0c(player, slot);
    }
    if (func_ov020_021c06ec(player, slot) == 0) {
        return 0;
    }
    if (position == 0) {
        if (Ov020_GetSlot(player, slot)->faceUp == 0) {
            if (func_ov020_021c7e30(player) != 0) {
                if (Card_IsToon(Ov020_GetSlot(player, slot)->card.id) != 0) {
                    if (Ov020_CanSpecialSummon(player) == 0 ||
                            Ov020_HasFaceUpToonWorld(player) == 0) {
                        return 0;
                    }
                }
                func_ov020_0223f0ec(player, slot);
                return 1;
            }
        } else if (Ov020_GetSlot(player, slot)->battlePosition != 0) {
            if (func_ov020_021c23f8(0x17a6, player, slot) != 0) {
                if (func_ov020_021c4ba4(player, slot) >= 4) {
                    return 0;
                }
            }
            func_ov020_021d39e8(player, slot, 0, 0, 1);
            return 1;
        }
    } else if (position == 1) {
        if (Ov020_GetSlot(player, slot)->battlePosition == 0) {
            if (func_ov020_021c23f8(0x15fb, player, slot) != 0) {
                return 0;
            }
            func_ov020_021d39e8(player, slot, 0, 0, 1);
            return 1;
        }
    }
    return 0;
}
