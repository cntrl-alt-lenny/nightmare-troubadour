#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6C;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_FilterOtherHandCard(int player, int slot, int index);
extern int Ov020_FilterOtherHandMonster(int player, int slot, int index);
extern int Ov020_FilterFengshengMirrorSpirit(int player, int slot, int index);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_022448b4(int player, int (*accepts)(int player, int slot, int index));
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern int Ov020_IsTargetPicked(void);
extern void Ov020_QueueShowTargetCopy(int player, int area, int value);

int func_ov020_0223a558(int player, int effectId, int reveal) {
    int (*filter)(int player, int slot, int index) = Ov020_FilterOtherHandCard;
    int opponent;
    Ov020CardWord *card;

    switch (effectId) {
    case 0x1546:
        filter = Ov020_FilterOtherHandMonster;
        break;
    case 0x1509:
        filter = Ov020_FilterFengshengMirrorSpirit;
        break;
    }

    switch (data_ov020_0228204c.requestState) {
    case 0:
        Ov020_ShowPrompt(player, 0xf4);
        data_ov020_0228204c.requestState++;
        return 0;
    case 1:
        if (reveal) {
            Ov020_QueueSetHandOpen(1 - player, 1);
        }
        data_ov020_0228204c.requestState++;
        return 0;
    case 2:
        if (gOv020_PlayerTypes[player] == 1) {
            opponent = 1 - player;
            Ov020_QueueCommand((opponent ? 0x8000 : 0) | 0x51, 0, 0, 0);
            if (reveal) {
                data_ov020_02282a4c.unk6C = func_ov020_022448b4(player, filter);
            } else {
                data_ov020_02282a4c.unk6C = Ov020_Random(gOv020_HandCounts[opponent & 1].value);
            }
            data_ov020_0228204c.requestState = 4;
            return 0;
        }
        func_ov020_0222c5a4(filter);
        data_ov020_0228204c.requestState++;
        return 0;
    case 3:
        if (!Ov020_IsTargetPicked()) {
            data_ov020_0228204c.requestState = 0;
            return 0;
        }
        data_ov020_02282a4c.unk6C = data_ov020_0228204c.selectedIndex;
        data_ov020_0228204c.requestState++;
        return 0;
    case 4:
        opponent = 1 - player;
        card = &gOv020_Duel.players[opponent & 1].hand[data_ov020_02282a4c.unk6C];
        Ov020_QueueShowTargetCopy(opponent, 0xb, card->player + card->index * 2);
        data_ov020_0228204c.requestState++;
        return 0;
    case 5:
        if (reveal) {
            Ov020_QueueSetHandOpen(1 - player, 0);
        }
        data_ov020_0228204c.requestState++;
        return 0;
    }
    return 1;
}
