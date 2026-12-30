#include "game/deck_cards.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

extern DeckCards data_ov020_0227d3c8[2];
extern DeckCards data_ov020_0227d4b0;

extern void func_ov020_021b7774(void);
extern void func_ov020_021bd1d4(int player, void *deck);
extern void Ov020_ShuffleDeck(int player);
extern int func_ov020_02255098(int kind, int a, int b, int c);
extern void Ov020_QueueStoredCommands(int allCommands);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int func_ov020_021b75bc(void) {
    func_ov020_021b7774();
    gOv020_Duel.players[0].lifePoints = 8000;
    gOv020_Duel.players[1].lifePoints = 8000;
    func_ov020_021bd1d4(0, data_ov020_0227d3c8);
    func_ov020_021bd1d4(1, &data_ov020_0227d4b0);
    data_ov020_0227f9cc.randomSeed = gOv020_DuelInfo.randomSeed;
    Ov020_ShuffleDeck(gOv020_DuelInfo.startingPlayer);
    Ov020_ShuffleDeck(1 - gOv020_DuelInfo.startingPlayer);
    func_ov020_02255098(13, 0, gOv020_Duel.players[0].lifePoints, 0);
    func_ov020_02255098(13, 1, gOv020_Duel.players[1].lifePoints, 0);
    func_ov020_02255098(20, 0, 13, 0);
    func_ov020_02255098(20, 1, 13, 0);
    func_ov020_02255098(20, 0, 12, 0);
    func_ov020_02255098(20, 1, 12, 0);
    data_ov020_0227f9cc.turnPlayer = gOv020_DuelInfo.startingPlayer;
    if (gOv020_DuelInfo.playerType[0] == 3) {
        Ov020_QueueStoredCommands(0);
    } else if (data_ov020_0227f9cc.linked == 0
            || gOv020_DuelInfo.startingPlayer != (gOv020_DuelInfo.localPlayer ^ 1)) {
        Ov020_QueueCommand(1, 0, 0, 0);
        Ov020_QueueCommand((data_ov020_0227f9cc.turnPlayer ? 0x8000 : 0) | 0x53, 0, 5, 0);
        Ov020_QueueCommand(((1 - data_ov020_0227f9cc.turnPlayer) ? 0x8000 : 0) | 0x53, 0, 5, 0);
    }
    return 1;
}
