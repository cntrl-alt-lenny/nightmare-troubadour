#include "../game/ov020_player.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_02242fa8(int player, int target, int slot, int a, int b);
extern u32 Card_GetAttribute(int id);
extern unsigned int Ov020_Random(unsigned int upperBound);
extern void func_ov020_021b67f8(int text, int low, int high);

int func_ov020_022394f4(int player, int options) {
    int low = options & 0xff;
    int high = ((u16)options >> 8) & 0xff;
    int i;
    int j;
    int slot;
    int attribute;
    int start;
    int bit;
    int first;
    int mask;

    switch (data_ov020_0227fc6c.requestState) {
    case 0:
        if (gOv020_PlayerTypes[player] == 1) {
            data_ov020_0227fc6c.dialogResult = 0;
            slot = -1;
            for (i = 0; i < 2; i++) {
                slot = func_ov020_02242fa8(player, 1 - player, slot, 1, 0);
                if (slot >= 0) {
                    attribute = Card_GetAttribute(Ov020_GetSlot(1 - player, slot)->card.id);
                    if (attribute > 0 && attribute < 7) {
                        bit = 1 << (attribute - 1);
                        if ((high & bit) && low) {
                            data_ov020_0227fc6c.dialogResult |= bit;
                            high ^= bit;
                            low--;
                        }
                    }
                }
            }
            for (i = 0; i < low; i++) {
                start = Ov020_Random(6);
                for (j = 0; j < 6; j++) {
                    bit = 1 << ((j + start) % 6);
                    if (high & bit) {
                        high ^= bit;
                        data_ov020_0227fc6c.dialogResult |= bit;
                        break;
                    }
                }
            }
        } else {
            func_ov020_021b67f8(0xf2, low, high);
        }
        data_ov020_0227fc6c.requestState++;
        return 0;
    case 1:
        mask = data_ov020_0227fc6c.dialogResult;
        first = 1;
        while (!(mask & (1 << (first - 1)))) {
            first++;
        }
        data_ov020_0228066c.replyValues[0] = mask;
        data_ov020_0228066c.replyValues[1] = first;
        return 1;
    }
    return 1;
}
