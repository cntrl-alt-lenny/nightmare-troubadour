#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

typedef struct {
    int serial[3][2];
} Unk_0227e694;

extern const Unk_0227e694 data_ov020_0227c050;
extern const int data_ov020_02274158[3];
extern int func_ov020_021c4a50(int player, int slot);
extern int func_ov020_021c4a60(int player, int slot);
extern int Ov020_IsUnaffectedBySpell(int player, int slot, int opposing);
extern void Ov020_QueueShowActiveCardEffects(int player, u16 cardId);
extern void func_ov020_021d86fc(void);
extern void func_ov020_021d3b6c(int player, int slot, int c, int d, int cardId);
extern void Ov020_EndEventGroup(void);

int func_ov020_02228778(void) {
    Unk_0227e694 latest = data_ov020_0227c050;
    int positionEffect[2][5];
    int changed = 0;
    int side, applies, latestSerial, changes, rule, player, slot;
    int activeCount = 0;

    for (player = 0; player < 2; player++) {
        for (slot = 5; slot < 10; slot++) {
            if (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
                    (Ov020_GetSlot(player, slot)->faceUp &
                     ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
                for (rule = 0; rule < 3; rule++) {
                    if (data_ov020_02274158[rule] == Ov020_GetSlot(player, slot)->card.id) {
                        int serial = Ov020_GetSlot(player, slot)->serial;
                        activeCount++;
                        latest.serial[rule][player] = latest.serial[rule][player] > serial
                                                              ? latest.serial[rule][player]
                                                              : serial;
                    }
                }
            }
        }
    }
    if (activeCount == 0) {
        return 0;
    }
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 4; slot++) {
            if (Ov020_GetSlot(player, slot)->card.id != 0 &&
                    Ov020_GetSlot(player, slot)->faceUp != 0) {
                latestSerial = latest.serial[0][0] > latest.serial[0][1] ? latest.serial[0][0]
                                                                         : latest.serial[0][1];
                positionEffect[player][slot] = 0;
                if (latestSerial >= 0) {
                    positionEffect[player][slot] = 0x15fb;
                }
                if (latest.serial[1][0] > latestSerial || latest.serial[1][1] > latestSerial) {
                    if (func_ov020_021c4a50(player, slot) == 1) {
                        positionEffect[player][slot] = 0x10ef;
                    }
                }
                if (func_ov020_021c4a60(player, slot) >= 4) {
                    if (latest.serial[2][player] > latestSerial &&
                            Ov020_IsUnaffectedBySpell(player, slot, 0) == 0) {
                        positionEffect[player][slot] = 0x17a6;
                    }
                    if (latest.serial[2][1 - player] > latestSerial &&
                            Ov020_IsUnaffectedBySpell(player, slot, 1) == 0) {
                        positionEffect[player][slot] = 0x17a6;
                    }
                }
            }
        }
    }
    for (rule = 0; rule < 3; rule++) {
        if (latest.serial[rule][0] >= 0 || latest.serial[rule][1] >= 0) {
            changes = 0;
            for (side = 0; side < 2; side++) {
                player = data_ov020_0227f9cc.turnPlayer ^ side;
                for (slot = 0; slot <= 4; slot++) {
                    if (Ov020_GetSlot(player, slot)->card.id != 0 &&
                            Ov020_GetSlot(player, slot)->faceUp != 0) {
                        if (data_ov020_02274158[rule] == positionEffect[player][slot]) {
                            applies = 0;
                            switch (data_ov020_02274158[rule]) {
                            case 0x10ef:
                            case 0x17a6:
                                applies = Ov020_GetSlot(player, slot)->battlePosition == 0;
                                break;
                            case 0x15fb:
                                applies = Ov020_GetSlot(player, slot)->battlePosition;
                                break;
                            }
                            if (applies) {
                                if (changes++ == 0) {
                                    Ov020_QueueShowActiveCardEffects(-1, data_ov020_02274158[rule]);
                                }
                                func_ov020_021d86fc();
                                func_ov020_021d3b6c(player, slot, 0, 0, data_ov020_02274158[rule]);
                                Ov020_EndEventGroup();
                                changed = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return changed;
}
