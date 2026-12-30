#include "game/ov020_chain_state.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

extern Ov020Effect data_ov020_02280574[];
extern char data_ov020_0227e064[];

extern int func_ov020_02220474(Ov020Effect *effect, int player, int applyFilter);
extern int func_ov020_0224a318(int player, Ov020Effect *effect);
extern int func_ov020_022205f4(int player, int applyFilter);
extern int func_ov020_0224a404(int player);
extern void Ov020_SendShortLinkMessage(int message, int first, int second, int third);
extern void Ov020_CopyDialogText(char *destination, unsigned int text);
extern void Ov020_AppendDialogText(char *destination, unsigned int text);
extern int Card_IsMonster(int id);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_022200a4(char *destination);
extern void func_ov020_021b89c8(int text);
extern void func_ov020_0222c5d8(int kind);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int func_ov020_0221f798(void) {
    char prompt[0x100];
    Ov020Effect *card;
    int player = gOv020_DuelInfo.localPlayer;
    int pass;

    card = 0;
    if (gOv020_Chain.replyingToChain != 0) {
        card = &data_ov020_02280574[gOv020_Chain.unk590 - 1];
    }
    switch (gOv020_Chain.linkReplyState) {
    case 0:
        if (gOv020_PlayerTypes[player] == 1) {
            if (gOv020_Chain.replyingToChain != 0) {
                if (func_ov020_02220474(card, player, 1) != 0 &&
                        func_ov020_0224a318(player, card) != 0) {
                    gOv020_Chain.linkReplyState = 4;
                    return 0;
                }
            } else {
                if (func_ov020_022205f4(player, 1) != 0 &&
                        func_ov020_0224a404(player) != 0) {
                    gOv020_Chain.linkReplyState = 4;
                    return 0;
                }
            }
            Ov020_SendShortLinkMessage(0x10, 0, 0, 0);
            return 1;
        }
        pass = 0;
        if (data_ov020_0228204c.idle < 0) {
            pass = 1;
        } else if (data_ov020_0228204c.idle == 0) {
            if (gOv020_Chain.replyingToChain != 0) {
                pass = func_ov020_02220474(card, player, 1) == 0;
            } else {
                pass = func_ov020_022205f4(player, 1) == 0;
            }
        }
        if (pass) {
            Ov020_SendShortLinkMessage(0x10, 0, 0, 0);
            return 1;
        }
        gOv020_Chain.linkReplyState++;
    case 1:
        if (gOv020_Chain.replyingToChain != 0) {
            if (func_ov020_02220474(card, player, 0) == 0) {
                Ov020_CopyDialogText(prompt, 0xcd);
                Ov020_AppendDialogText(prompt, (unsigned int)data_ov020_0227e064);
                Ov020_AppendDialogText(prompt, 0xce);
            } else if (Card_IsMonster(card->id) != 0) {
                Ov020_FormatText(prompt, 7, Card_GetName(card->id));
            } else {
                Ov020_FormatText(prompt, 8, Card_GetName(card->id));
            }
        } else {
            if (func_ov020_022205f4(player, 0) == 0) {
                Ov020_CopyDialogText(prompt, 0xcc);
                Ov020_AppendDialogText(prompt, (unsigned int)data_ov020_0227e064);
                Ov020_AppendDialogText(prompt, 0xce);
            } else {
                func_ov020_022200a4(prompt);
            }
        }
        func_ov020_021b89c8((int)prompt);
        gOv020_Chain.linkReplyState++;
        return 0;
    case 2:
        if (data_ov020_0228204c.dialogResult != 0) {
            gOv020_Chain.linkReplyState++;
            data_ov020_0228204c.selectionDone = 0;
            return 0;
        }
        Ov020_SendShortLinkMessage(0x10, 0, 0, 0);
        return 1;
    case 3:
        if (gOv020_Chain.replyingToChain != 0) {
            func_ov020_0222c5d8(5);
        } else {
            func_ov020_0222c5d8(4);
        }
        gOv020_Chain.linkReplyState++;
        return 0;
    case 4:
        if (data_ov020_0228204c.selectionDone == 0) {
            gOv020_Chain.linkReplyState = 1;
            return 0;
        }
        if (data_ov020_0228204c.selectedAction != 3) {
            data_ov020_0228204c.actionRunning = 1;
            gOv020_Chain.linkReplyState--;
            return 0;
        }
        data_ov020_0228204c.selectionDone = 0;
        if (gOv020_Chain.replyingToChain != 0) {
            Ov020_QueueCommand((data_ov020_0228204c.selectedPlayer != 0 ? 0x8000 : 0) | 0x60, 0, 0, 0);
        }
        gOv020_Chain.linkReplyState++;
        return 0;
    case 5:
        if (gOv020_Chain.replyingToChain != 0) {
            Ov020_SendShortLinkMessage(0x11, (u16)data_ov020_0228204c.selectedPlayer,
                    (u16)data_ov020_0228204c.selectedArea, (u16)data_ov020_0228204c.selectedIndex);
        } else {
            Ov020_SendShortLinkMessage(0xe, (u16)data_ov020_0228204c.selectedPlayer,
                    (u16)data_ov020_0228204c.selectedArea, (u16)data_ov020_0228204c.selectedIndex);
        }
        return 1;
    }
    return 1;
}
