#include "game/ov020_duel.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x5e];
    u16 unk5e;
    u8 pad60[0xc];
    u16 unk6c[8];
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern void Ov020_ShowPrompt(int player, int text);

int func_ov020_0223b160(int player, int card) {
    u32 count;
    Unk_02282a4c *reply;
    int i;
    Ov020CardWord *ordered;
    Ov020CardWord *chosen;

    switch (data_ov020_0228204c.requestState) {
    case 0:
        switch (card) {
        case 0x132f:
        case 0x13ed:
        case 0x1717:
        case 0x17f4:
            Ov020_ShowPrompt(player, 0xf6);
            break;
        case 0x14ee:
        case 0x1522:
        case 0x1531:
        case 0x166b:
            if (Ov020_CountListableCards(player, card, data_ov020_02282a4c.unk5e) == 0) {
                Ov020_ShowPrompt(player, 0xd);
                data_ov020_02282a4c.unk6c[0] = 0;
                data_ov020_02282a4c.unk6c[1] = 0;
                return 1;
            }
            Ov020_ShowPrompt(player, 0x121);
            break;
        case 0x1712:
        case 0x1818:
            Ov020_ShowPrompt(player, 0x11d);
            break;
        }
        data_ov020_0228204c.requestState++;
        return 0;
    case 1:
        switch (card) {
        case 0x132f:
        case 0x1717:
        case 0x1818:
            Ov020_OpenCardList(player, 6, card, 1);
            break;
        case 0x13ed:
            Ov020_OpenCardList(player, 0x49, card, 0);
            break;
        case 0x14ee:
        case 0x1712:
            count = data_ov020_02282a4c.unk5e;
            if (count >= 0x20) {
                count = 0x20;
            }
            Ov020_OpenCardList(player, count + 6, card, 0);
            break;
        case 0x1522:
        case 0x1531:
        case 0x166b:
        case 0x17f4:
            Ov020_OpenCardList(player, 6, card, data_ov020_02282a4c.unk5e);
            break;
        }
        data_ov020_0228204c.requestState++;
        return 0;
    case 2:
        switch (card) {
        case 0x14ee:
        case 0x1712:
            count = data_ov020_0228204c.dialogResult;
            if (count > 7) {
                count = 7;
            }
            reply = &data_ov020_02282a4c;
            reply->unk6c[0] = count;
            for (i = 0; i < reply->unk6c[0]; i++) {
                ordered = Ov020_GetListCardByOrder(i + 1);
                gOv020_Duel.replyValues[i + 1] =
                    ordered->player + (Ov020_GetListCardByOrder(i + 1)->index << 1);
            }
            return 1;
        default:
            data_ov020_02282a4c.unk6c[0] = Ov020_GetChosenListCard()->id;
            chosen = Ov020_GetChosenListCard();
            data_ov020_02282a4c.unk6c[1] =
                chosen->player + (Ov020_GetChosenListCard()->index << 1);
            return 1;
        }
    }
    return 0;
}
