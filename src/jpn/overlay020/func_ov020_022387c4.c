#include "../game/ov020_field_selection.h"
#include "game/ov020_ai_filter.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

typedef int (*TargetFilter)(int player, int area, int index);

extern int func_ov020_02238ae0(int player, int area, int index);
extern int Ov020_ShowHandCardPrompt(int text);
extern int func_ov020_02255098(int kind, int a, int b, int c);
extern void func_ov020_0222a188(TargetFilter filter);
extern int Ov020_IsTargetPicked(void);
extern void func_ov020_021d2a78(int player, int handIndex);
extern void func_ov020_021d2f88(int player, int handIndex);
extern void Ov020_DiscardHandCard(int player, int handIndex, int opposing);

int func_ov020_022387c4(int player, int count, int flags) {
    int asCost;
    int send;
    int hasChoice;
    int monstersOnly;
    int opposingEffect;
    int spellsOnly;
    u32 i;

    hasChoice = 0;
    i = 0;
    monstersOnly = flags & 1;
    opposingEffect = flags & 2;
    spellsOnly = flags & 8;
    asCost = flags & 0x10;
    send = flags & 0x20;
    if (i < gOv020_HandCounts[player & 1].value) {
        do {
            if (func_ov020_02238ae0(player, 11, i)) {
                hasChoice = 1;
                break;
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    if (!hasChoice) {
        return 1;
    }
    switch (data_ov020_0227f9cc.requestState) {
    case 0:
        data_ov020_022803cc.replyValues[1] = count;
        data_ov020_0227f9cc.requestState++;
        if (gOv020_PlayerTypes[player] != 1) {
            if (send) {
                Ov020_ShowHandCardPrompt(0x3d);
            } else if (spellsOnly) {
                Ov020_ShowHandCardPrompt(0x14);
            } else if (monstersOnly) {
                Ov020_ShowHandCardPrompt(0x29);
            } else {
                Ov020_ShowHandCardPrompt(0xeb);
            }
        }
        return 0;
    case 1:
        if (data_ov020_022803cc.replyValues[1] == 0) {
            return 1;
        }
        if (gOv020_PlayerTypes[player] == 1) {
            func_ov020_0224b90c(player, 2, func_ov020_02238ae0);
        } else {
            u32 index = gOv020_HandCounts[player & 1].value - 1;
            if (index >= data_ov020_0227f9cc.selectedIndex - 1) {
                index = data_ov020_0227f9cc.selectedIndex - 1;
            }
            func_ov020_02255098(7, player, 11, index);
            func_ov020_0222a188(func_ov020_02238ae0);
        }
        data_ov020_0227f9cc.requestState++;
        return 0;
    case 2:
        if (Ov020_IsTargetPicked()) {
            data_ov020_022803cc.replyValues[2] = data_ov020_0227f9cc.selectedIndex;
            data_ov020_0227f9cc.requestState++;
            return 0;
        }
        data_ov020_0227f9cc.requestState--;
        return 0;
    case 3:
        if (send) {
            int selected = data_ov020_022803cc.replyValues[2];
            if (asCost) {
                func_ov020_021d2a78(player, selected);
            } else {
                func_ov020_021d2b18(player, &gOv020_Duel.players[player & 1].hand[selected],
                        opposingEffect != 0);
            }
        } else {
            int selected = data_ov020_022803cc.replyValues[2];
            if (asCost) {
                func_ov020_021d2f88(player, selected);
            } else {
                Ov020_DiscardHandCard(player, selected, opposingEffect);
            }
        }
        data_ov020_022803cc.replyValues[1]--;
        data_ov020_0227f9cc.requestState -= 2;
        return 0;
    }
    return 1;
}
