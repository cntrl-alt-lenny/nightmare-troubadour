#include "../game/ov020_prompt.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CountMonsters(int player);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern char *Card_GetTypeName(int type);
extern int func_ov020_021eaff4(int id, int index);
extern void func_ov020_021b685c(int text, int first, int second, int third, int fourth, u32 flags);
extern char *Card_GetAttributeName(int attribute);
extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);

/* Text parameters take either a message number or the address of a string. */
int func_ov020_0223764c(int player, int effectId, int value) {
    char message[256];
    char format[256];
    int numbers[2];
    int i;
    int count;

    switch (data_ov020_0227fc6c.requestState) {
    case 0:
        if (gOv020_PlayerTypes[player] == 1) {
            switch (effectId) {
            case 0xfe0:
            case 0x140d:
            case 0x1488:
                data_ov020_0228066c.replyValues[0] = 1;
                break;
            case 0x1544:
                data_ov020_0228066c.replyValues[0] = gOv020_HandCounts[player & 1].value == 0;
                break;
            case 0x153f:
                data_ov020_0228066c.replyValues[0] = Ov020_Random(3);
                break;
            case 0x167a:
                data_ov020_0228066c.replyValues[0] =
                    gOv020_Duel.players[player & 1].lifePoints < gOv020_Duel.players[(1 - player) & 1].lifePoints;
                break;
            case 0x1300:
                data_ov020_0228066c.replyValues[0] =
                    data_ov020_0227fc6c.turnPlayer != player &&
                    Ov020_CountMonsters(player) > Ov020_CountMonsters(1 - player);
                break;
            case 0x12fd:
                data_ov020_0228066c.replyValues[0] = gOv020_Duel.players[player & 1].lifePoints < 2000;
                break;
            default:
                data_ov020_0228066c.replyValues[0] = 0;
                break;
            }
            return 1;
        }
        data_ov020_0227fc6c.requestState++;
        return 0;
    case 1:
        switch (effectId) {
        case 0xfe0:
            Ov020_FormatText(message, 0xe3, Card_GetName(effectId));
            Ov020_AskYesNo(Ov020_TextMessage(message));
            break;
        case 0x10d6:
            Ov020_FormatText(message, 0x108, (const char *)0x1ac);
            Ov020_ShowPrompt(player, Ov020_TextMessage(message));
            break;
        case 0x12f3:
            Ov020_ShowPrompt(player, 0x11);
            break;
        case 0x135b:
            if (value != 0) {
                Ov020_ShowPrompt(player, 0x11);
            } else {
                Ov020_ShowPrompt(player, 0xed);
            }
            break;
        case 0x1357:
            Ov020_FormatText(message, 0x108, Card_GetTypeName(value));
            Ov020_ShowPrompt(player, Ov020_TextMessage(message));
            break;
        case 0x139c:
            Ov020_AskYesNo(0xe1);
            break;
        case 0x140d:
            Ov020_AskYesNo(0xb);
            break;
        case 0x1488:
            Ov020_FormatText(message, 0xe, Card_GetName(effectId));
            Ov020_AskYesNo(Ov020_TextMessage(message));
            break;
        case 0x10f8:
        case 0x1298:
        case 0x12c6:
        case 0x1388:
        case 0x14e0:
        case 0x1519:
        case 0x1522:
        case 0x1532:
        case 0x153d:
        case 0x1581:
        case 0x1599:
        case 0x15a5:
        case 0x15e7:
        case 0x15f1:
        case 0x15f7:
        case 0x161e:
        case 0x1656:
        case 0x1679:
        case 0x1685:
        case 0x1686:
        case 0x175a:
        case 0x1776:
        case 0x1841:
        case 0x184e:
            Ov020_FormatText(message, 0x108, (const char *)func_ov020_021eaff4(effectId, value));
            Ov020_ShowPrompt(player, Ov020_TextMessage(message));
            break;
        case 0x153f: {
            int first = func_ov020_021eaff4(effectId, 0);
            int second = func_ov020_021eaff4(effectId, 1);
            int third = func_ov020_021eaff4(effectId, 2);
            func_ov020_021b685c(0x104, first, second, third, 0, 0xf);
            break;
        }
        case 0x1544: {
            int first;
            int second;
            u32 options = 0;

            if (gOv020_HandCounts[player & 1].value != 0) {
                options |= 1;
            }
            if (Ov020_CountMonsters(player) != 0) {
                options |= 2;
            }
            first = func_ov020_021eaff4(effectId, 0);
            second = func_ov020_021eaff4(effectId, 1);
            func_ov020_021b685c(0x103, first, second, 0, 0, options);
            break;
        }
        case 0x1368:
        case 0x1568:
        case 0x1590:
        case 0x169d:
        case 0x16d3:
        case 0x1803:
            Ov020_FormatText(message, 0x108, Card_GetName(value));
            Ov020_ShowPrompt(player, Ov020_TextMessage(message));
            break;
        case 0x15f3:
            Ov020_ShowPrompt(player, 0x7b);
            break;
        case 0x167a:
            Ov020_AskYesNo(0x12a);
            break;
        case 0x16df:
            Ov020_ShowPrompt(player, 0x3a);
            break;
        case 0x1717:
            Ov020_ShowPrompt(player, 0xd);
            break;
        case 0x171f:
            Ov020_FormatText(message, 0x108, Card_GetAttributeName(value));
            Ov020_ShowPrompt(player, Ov020_TextMessage(message));
            break;
        case 0x1739:
            /* This prompt requires exactly two selected die faces in bits 1 to 6. */
            count = 0;
            for (i = 1; i <= 6; i++) {
                if (value & (1 << i)) {
                    numbers[count++] = i;
                }
            }
            Ov020_FormatDialogNumber(format, (const char *)0x129, numbers[0]);
            Ov020_FormatDialogNumber(message, format, numbers[1]);
            Ov020_ShowPrompt(player, Ov020_TextMessage(message));
            break;
        default:
            Ov020_FormatText(message, 0xfa, Card_GetName(effectId));
            Ov020_AskYesNo(Ov020_TextMessage(message));
            break;
        }
        data_ov020_0227fc6c.requestState++;
        return 0;
    default:
        data_ov020_0228066c.replyValues[0] = data_ov020_0227fc6c.dialogResult;
        return 1;
    }
}
