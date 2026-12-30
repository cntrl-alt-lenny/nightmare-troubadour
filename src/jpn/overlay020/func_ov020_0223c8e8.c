#include "../game/ov020_field_selection.h"
#include "game/ov020_ai_filter.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_0223aedc(int cardId);
extern char *Card_GetTypeName(int type);
extern char *Card_GetAttributeName(int attribute);
extern u32 Card_GetAttribute(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern void Ov020_OpenCardList(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetListCardByOrder(int index);
extern void func_ov020_021d25f0(int player, Ov020CardWord *card, int opposing);
extern void func_ov020_0222a188(int (*filter)(int player, int slot, int index));
extern int Ov020_IsTargetPicked(void);
extern int Ov020_RemoveOwnSlotFromPlay(int player, int slot, int flags);
extern int func_ov020_0223e18c(int player, int area, int index);

int func_ov020_0223c8e8(void) {
    char message[256];
    char format[256];
    char *materialName;
    int required;

    switch (data_ov020_0227d1c0.phase) {
    case 0:
        required = func_ov020_0223aedc(data_ov020_0227d1c0.card);
        switch (data_ov020_0227d1c0.card) {
        case 0x1466:
            materialName = Card_GetTypeName(3);
            break;
        case 0x16c9:
        case 0x16cb:
        case 0x16e4:
            materialName = Card_GetAttributeName(data_ov020_0227d1c0.unk16 ? 2 : 1);
            break;
        default:
            materialName = Card_GetAttributeName(Card_GetAttribute(data_ov020_0227d1c0.card));
            break;
        }
        data_ov020_0227d1c0.unk15 = required;
        if (Ov020_SlotHasEffect(data_ov020_0227d1c0.player, 0xb, 0x14a0)) {
            if (required >= 2) {
                Ov020_FormatText(format, 0xd6, materialName);
                Ov020_FormatDialogNumber(message, format, required);
            } else {
                Ov020_FormatText(message, 0xd8, materialName);
            }
            data_ov020_0227d1c0.phase = 5;
        } else {
            if (required >= 2) {
                Ov020_FormatText(format, 0xd7, materialName);
                Ov020_FormatDialogNumber(message, format, required);
            } else {
                Ov020_FormatText(message, 0xd9, materialName);
            }
            data_ov020_0227d1c0.phase++;
        }
        if (gOv020_PlayerTypes[data_ov020_0227d1c0.player] != 1) {
            Ov020_ShowPrompt(data_ov020_0227d1c0.player, Ov020_TextMessage(message));
        }
        return 0;
    case 1:
        Ov020_OpenCardList(data_ov020_0227d1c0.player,
                (data_ov020_0227d1c0.unk15 < 0x20 ? data_ov020_0227d1c0.unk15 : 0x20) + 6,
                data_ov020_0227d1c0.card, data_ov020_0227d1c0.unk16);
        data_ov020_0227d1c0.phase++;
        data_ov020_0227d1c0.unk15 = 0;
        return 0;
    case 2:
        required = func_ov020_0223aedc(data_ov020_0227d1c0.card);
        data_ov020_0227d1c0.unk15++;
        if (data_ov020_0227d1c0.unk15 <= required) {
            func_ov020_021d25f0(data_ov020_0227d1c0.player,
                    Ov020_GetListCardByOrder(data_ov020_0227d1c0.unk15), 0);
            return 0;
        } else {
            data_ov020_0227d1c0.phase++;
            return 0;
        }
    case 3:
        if (data_ov020_0227d1c0.card == 0x16c9 || data_ov020_0227d1c0.card == 0x16cb
                || data_ov020_0227d1c0.card == 0x16e4) {
            if (data_ov020_0227d1c0.unk16++ == 0) {
                data_ov020_0227d1c0.phase = 0;
                return 0;
            }
        }
        data_ov020_0227d1c0.count = 0;
        return 1;
    case 5:
        if (gOv020_PlayerTypes[data_ov020_0227d1c0.player] == 1) {
            func_ov020_0224b90c(data_ov020_0227d1c0.player, data_ov020_0227d1c0.card,
                    func_ov020_0223e18c);
        } else {
            func_ov020_0222a188(func_ov020_0223e18c);
        }
        data_ov020_0227d1c0.phase++;
        return 0;
    case 6:
        if (Ov020_IsTargetPicked()) {
            Ov020_RemoveOwnSlotFromPlay(data_ov020_0227f9cc.selectedPlayer,
                    data_ov020_0227f9cc.selectedArea + data_ov020_0227f9cc.selectedIndex, 0);
            data_ov020_0227d1c0.unk15--;
            if (data_ov020_0227d1c0.unk15 == 0) {
                data_ov020_0227d1c0.phase = 3;
                return 0;
            }
        }
        data_ov020_0227d1c0.phase--;
        return 0;
    }
    return 0;
}
