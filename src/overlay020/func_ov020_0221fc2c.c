#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    char pad0[0x300];
    unsigned int unk300_0 : 10;
    unsigned int unk300_10 : 1;
    unsigned int unk300_11 : 21;
} Unk_0227ff30;

extern Unk_0227ff30 data_ov020_0227ff30;
extern char data_ov020_0227e064[];

extern int func_ov020_021ba614(void);
extern int func_ov020_0222b3e8(void);
extern int func_ov020_0222ab60(void);
extern int func_ov020_022205f4(int player, int mode);
extern int func_ov020_0224a404(int player);
extern void Ov020_CopyDialogText(char *destination, unsigned int text);
extern void Ov020_AppendDialogText(char *destination, unsigned int text);
extern void func_ov020_022200a4(char *destination);
extern void func_ov020_021b89c8(int text);
extern void func_ov020_0222c5d8(int kind);
extern void func_ov020_02220d9c(int kind);
extern int Card_IsMonster(int id);
extern void Ov020_ActivateSelectedHandMonster(void *previous);
extern void func_ov020_0222d474(int activate, int reply, void *previous);
extern void Ov020_ChooseAreaAction(int unused, int player, int filter);
extern void func_ov020_0222d6bc(void *previous);

int func_ov020_0221fc2c(void) {
    char prompt[0x100];
    int step = gOv020_Chain.eventReplyState;
    int player = gOv020_Chain.replyPlayer;

    switch (step) {
    case 0:
        if (func_ov020_021ba614() != 0) {
            return 1;
        }
        if (func_ov020_0222b3e8() != 0) {
            return 0;
        }
        if (func_ov020_0222ab60() != 0) {
            return 0;
        }
        gOv020_Chain.hasReply = 0;
        gOv020_Chain.eventReplyState++;
        if (gOv020_PlayerTypes[player] != 1 && gOv020_PlayerTypes[player] != 2) {
            if (data_ov020_0228204c.idle < 0 ||
                    (data_ov020_0228204c.idle == 0 && func_ov020_022205f4(player, 1) == 0)) {
                gOv020_Chain.eventReplyState = 50;
                return 0;
            }
        }
    case 1:
        if (gOv020_PlayerTypes[player] == 1) {
            if (func_ov020_022205f4(player, 1) != 0 && func_ov020_0224a404(player) != 0) {
                gOv020_Chain.eventReplyState = 11;
            } else {
                gOv020_Chain.eventReplyState = 50;
            }
        } else if (gOv020_PlayerTypes[player] == 2) {
            gOv020_Chain.eventReplyState = 20;
        } else {
            if (func_ov020_022205f4(player, 0) == 0) {
                Ov020_CopyDialogText(prompt, 0xcc);
                Ov020_AppendDialogText(prompt, (unsigned int)data_ov020_0227e064);
                Ov020_AppendDialogText(prompt, 0xce);
            } else {
                func_ov020_022200a4(prompt);
            }
            func_ov020_021b89c8((int)prompt);
            gOv020_Chain.eventReplyState++;
        }
        return 0;
    case 2:
        if (data_ov020_0228204c.dialogResult == 0) {
            gOv020_Chain.eventReplyState = 50;
            return 0;
        }
        gOv020_Chain.eventReplyState = 10;
        data_ov020_0228204c.selectionDone = 0;
        return 0;
    case 10:
        func_ov020_0222c5d8(4);
        gOv020_Chain.eventReplyState++;
        return 0;
    case 11:
        if (data_ov020_0228204c.selectionDone == 0) {
            gOv020_Chain.eventReplyState = 1;
            return 0;
        }
        if (data_ov020_0228204c.selectedAction == 3) {
            gOv020_Chain.eventReplyState = 30;
            return 0;
        }
        data_ov020_0228204c.actionRunning = 1;
        gOv020_Chain.eventReplyState = step - 1;
        return 0;
    case 20:
        func_ov020_02220d9c(1);
        gOv020_Chain.hasReply = 0;
        data_ov020_0227ff30.unk300_10 = 0;
        gOv020_Chain.eventReplyState++;
        return 0;
    case 21:
        if (!data_ov020_0227ff30.unk300_10) {
            return 0;
        }
        if (gOv020_Chain.hasReply == 0) {
            gOv020_Chain.eventReplyState = 50;
            return 0;
        }
        gOv020_Chain.eventReplyState = 30;
        return 0;
    case 30:
        switch (data_ov020_0228204c.selectedArea) {
        case 11:
            if (Card_IsMonster(data_ov020_0228204c.selectedId) != 0) {
                Ov020_ActivateSelectedHandMonster(0);
            } else {
                func_ov020_0222d474(1, 0, 0);
            }
            break;
        case 12:
        case 13:
        case 14:
        case 15:
            Ov020_ChooseAreaAction(0, data_ov020_0228204c.selectedPlayer, data_ov020_0228204c.selectedArea);
            break;
        default:
            func_ov020_0222d6bc(0);
            break;
        }
        if (data_ov020_0228204c.selectionDone != 0) {
            return 0;
        }
        gOv020_Chain.hasReply = 1;
        gOv020_Chain.awaitingReply = 0;
        return 1;
    case 50:
        gOv020_Chain.replyPlayer = 1 - player;
        if (gOv020_Chain.replyPlayer == data_ov020_0228204c.turnPlayer) {
            gOv020_Chain.eventCount = 0;
            gOv020_Chain.awaitingReply = 0;
            return 1;
        }
        gOv020_Chain.eventReplyState = 0;
        return 0;
    }
    return 1;
}
