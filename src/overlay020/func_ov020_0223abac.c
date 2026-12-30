#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(int player, int area, int index);

typedef struct {
    u8 pad0[0x6e];
    u16 unk6e;
    u16 unk70;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern int func_ov020_0223aec8(int player, int area, int index);
extern int Ov020_ShowHandCardPrompt(int text);
extern void func_ov020_0224dcf4(int player, int cardId, TargetFilter filter);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern void func_ov020_0222c570(TargetFilter filter);
extern int Ov020_IsTargetPicked(void);
extern void func_ov020_021d4cfc(int player, int handIndex);
extern void func_ov020_021d4d9c(int player, void *card, int a);
extern void func_ov020_021d520c(int player, int handIndex);
extern void Ov020_DiscardHandCard(int player, int handIndex, int opposing);

int func_ov020_0223abac(int player, int count, int flags) {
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
            if (func_ov020_0223aec8(player, 11, i)) {
                hasChoice = 1;
                break;
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    if (!hasChoice) {
        return 1;
    }
    switch (data_ov020_0228204c.requestState) {
    case 0:
        data_ov020_02282a4c.unk6e = count;
        data_ov020_0228204c.requestState++;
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
        if (data_ov020_02282a4c.unk6e == 0) {
            return 1;
        }
        if (gOv020_PlayerTypes[player] == 1) {
            func_ov020_0224dcf4(player, 2, func_ov020_0223aec8);
        } else {
            u32 index = gOv020_HandCounts[player & 1].value - 1;
            if (index >= data_ov020_0228204c.selectedIndex - 1) {
                index = data_ov020_0228204c.selectedIndex - 1;
            }
            Ov020_StartScreenCommand(7, player, 11, index);
            func_ov020_0222c570(func_ov020_0223aec8);
        }
        data_ov020_0228204c.requestState++;
        return 0;
    case 2:
        if (Ov020_IsTargetPicked()) {
            data_ov020_02282a4c.unk70 = data_ov020_0228204c.selectedIndex;
            data_ov020_0228204c.requestState++;
            return 0;
        }
        data_ov020_0228204c.requestState--;
        return 0;
    case 3:
        if (send) {
            int selected = data_ov020_02282a4c.unk70;
            if (asCost) {
                func_ov020_021d4cfc(player, selected);
            } else {
                func_ov020_021d4d9c(player, &gOv020_Duel.players[player & 1].hand[selected],
                        opposingEffect != 0);
            }
        } else {
            int selected = data_ov020_02282a4c.unk70;
            if (asCost) {
                func_ov020_021d520c(player, selected);
            } else {
                Ov020_DiscardHandCard(player, selected, opposingEffect);
            }
        }
        data_ov020_02282a4c.unk6e--;
        data_ov020_0228204c.requestState -= 2;
        return 0;
    }
    return 1;
}
