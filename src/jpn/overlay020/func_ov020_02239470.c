#include "../game/ov020_player.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_021c4a50(int player, int slot);
extern int func_ov020_02242430(int player, int id);
extern int func_ov020_02242d20(int player, int target, int slot, int a, int b);
extern u32 Card_GetType(int id);
extern unsigned int Ov020_Random(unsigned int upperBound);
extern int Ov020_AskForMonsterType(int text, int typeMask);

int func_ov020_02239470(int player, int effectId) {
    if (data_ov020_0227f9cc.requestState == 0) {
        u32 types = -1;

        if (effectId == 0x161c) {
            int side;
            int slot;

            types = 0;
            for (side = 0; side < 2; side++) {
                for (slot = 0; slot <= 4; slot++) {
                    if (Ov020_GetSlot(side, slot)->card.id != 0 && Ov020_GetSlot(side, slot)->faceUp != 0) {
                        types |= 1 << func_ov020_021c4a50(side, slot);
                    }
                }
            }
            types >>= 1;
        }
        if (gOv020_PlayerTypes[player] == 1) {
            int type = 0;

            switch (effectId) {
            case 0x1357:
                if (func_ov020_02242430(player, 0x12e0)) {
                    type = 10;
                }
                if (func_ov020_02242430(player, 0x13aa)) {
                    type = 15;
                }
                break;
            case 0x1358: {
                int opponent = 1 - player;
                int slot = func_ov020_02242d20(player, opponent, -1, 1, 0);

                if (slot >= 0) {
                    type = Card_GetType(Ov020_GetSlot(opponent, slot)->card.id);
                }
                break;
            }
            case 0x161c: {
                int opponent = 1 - player;
                int slot = func_ov020_02242d20(player, opponent, -1, 1, 1);

                if (slot >= 0 && Ov020_GetSlot(opponent, slot)->faceUp != 0) {
                    type = func_ov020_021c4a50(opponent, slot);
                }
                if (type == 0) {
                    for (slot = 0; slot <= 4; slot++) {
                        if (Ov020_GetSlot(opponent, slot)->card.id != 0 && Ov020_GetSlot(opponent, slot)->faceUp != 0) {
                            type = func_ov020_021c4a50(opponent, slot);
                            break;
                        }
                    }
                }
                if (type == 0) {
                    for (slot = 0; slot <= 4; slot++) {
                        if (Ov020_GetSlot(player, slot)->card.id != 0 && Ov020_GetSlot(player, slot)->faceUp != 0) {
                            type = func_ov020_021c4a50(player, slot);
                            break;
                        }
                    }
                }
                break;
            }
            }
            if (type == 0 || type >= 0x15) {
                type = Ov020_Random(0x14) + 1;
            }
            data_ov020_0227f9cc.dialogResult = type - 1;
        } else {
            Ov020_AskForMonsterType(0xf1, types);
        }
        data_ov020_0227f9cc.requestState++;
        return 0;
    }
    data_ov020_022803cc.replyValues[0] = data_ov020_0227f9cc.dialogResult;
    return 1;
}
