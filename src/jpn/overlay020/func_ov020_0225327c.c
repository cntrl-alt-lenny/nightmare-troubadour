#include "../game/ov020_player.h"

extern int data_ov020_0227d1fc[];

extern int func_ov020_02246bc0(int player);
extern int func_ov020_02245784(int player, int slot);
extern int func_ov020_021c05a8(int player, int slot);
extern int func_ov020_021c7cec(int player);
extern int Card_IsToon(int id);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_HasFaceUpToonWorld(int player);
extern void func_ov020_0223ee64(int player, int slot);
extern int func_ov020_021c22b4(int cardId, int player, int slot);
extern int func_ov020_021c4a60(int player, int slot);
extern int func_ov020_021d3820(int a, int b, int c, int d, int e);

int func_ov020_0225327c(int player, int slot, int ignoreAttackScores) {
    int position = -1;

    if (ignoreAttackScores == 0) {
        func_ov020_02246bc0(player);
        position = -(data_ov020_0227d1fc[slot] == 0);
    }
    if (position == -1) {
        position = func_ov020_02245784(player, slot);
    }
    if (func_ov020_021c05a8(player, slot) == 0) {
        return 0;
    }
    if (position == 0) {
        if (Ov020_GetSlot(player, slot)->faceUp == 0) {
            if (func_ov020_021c7cec(player) != 0) {
                if (Card_IsToon(Ov020_GetSlot(player, slot)->card.id) != 0) {
                    if (Ov020_CanSpecialSummon(player) == 0 ||
                            Ov020_HasFaceUpToonWorld(player) == 0) {
                        return 0;
                    }
                }
                func_ov020_0223ee64(player, slot);
                return 1;
            }
        } else if (Ov020_GetSlot(player, slot)->battlePosition != 0) {
            if (func_ov020_021c22b4(0x17a6, player, slot) != 0) {
                if (func_ov020_021c4a60(player, slot) >= 4) {
                    return 0;
                }
            }
            func_ov020_021d3820(player, slot, 0, 0, 1);
            return 1;
        }
    } else if (position == 1) {
        if (Ov020_GetSlot(player, slot)->battlePosition == 0) {
            if (func_ov020_021c22b4(0x15fb, player, slot) != 0) {
                return 0;
            }
            func_ov020_021d3820(player, slot, 0, 0, 1);
            return 1;
        }
    }
    return 0;
}
