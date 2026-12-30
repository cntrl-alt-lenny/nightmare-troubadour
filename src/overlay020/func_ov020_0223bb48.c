#include "game/ov020_list_actions.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_AiChooseOneListCard(int player, int card, int filter);
extern void Ov020_ShowPrompt(int player, int text);

int func_ov020_0223bb48(int player, int card, int filter) {
    Ov020CardWord *chosen;

    switch (data_ov020_0228204c.requestState) {
    case 0:
        if (gOv020_PlayerTypes[player] == 1) {
            Ov020_AiChooseOneListCard(player, card, filter);
            chosen = Ov020_GetChosenListCard();
            data_ov020_02282a4c.unk6c = Ov020_GetChosenListCard()->index * 2 + chosen->player;
            return 1;
        }
        switch (card) {
        case 0x133b:
        case 0x1488:
            Ov020_ShowPrompt(player, 0xf0);
            break;
        case 0x1365:
            Ov020_ShowPrompt(player, 0xef);
            break;
        default:
            return 1;
        }
        data_ov020_0228204c.requestState++;
        return 0;
    case 1:
        Ov020_OpenCardList(player, 6, card, filter);
        data_ov020_0228204c.requestState++;
        return 0;
    default:
        chosen = Ov020_GetChosenListCard();
        data_ov020_02282a4c.unk6c = Ov020_GetChosenListCard()->index * 2 + chosen->player;
        return 1;
    }
}
