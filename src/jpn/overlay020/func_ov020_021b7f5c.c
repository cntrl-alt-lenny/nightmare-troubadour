#include "../game/ov020_duel.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_duel_link.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_IsAtEndOfStoredCommandsStub(void);
extern int Ov020_IsPromptBusy(void);
extern int Ov020_RunFieldSelectionScreen(void);
extern int func_ov020_02236d5c(void);
extern int func_ov020_0223f240(void);
extern int func_ov020_021b8d28(void);
extern int func_ov020_021db9b4(void);
extern int func_ov020_022261f8(void);
extern int func_ov020_021b8430(void);
extern int func_ov020_02236454(void);
extern int Ov020_RunTurnStep(void);

int func_ov020_021b7f5c(void) {
    int busy;
    int firstPlayerType = gOv020_DuelInfo.playerType[0];
    int turnPlayer = data_ov020_0227f9cc.turnPlayer;

    if (firstPlayerType == 3) {
        return Ov020_IsAtEndOfStoredCommandsStub();
    }
    if ((data_ov020_0227f9cc.linked != 0 && data_ov020_0227d8b0.reply.unk300_5)
            || gOv020_Duel.over != 0) {
        return 1;
    }

    busy = Ov020_IsPromptBusy();
    if (busy == 0) {
        busy = Ov020_RunFieldSelectionScreen();
    }
    if (busy == 0) {
        busy = func_ov020_02236d5c();
    }
    if (busy == 0) {
        busy = func_ov020_0223f240();
    }
    if (busy == 0) {
        busy = func_ov020_021b8d28();
    }
    if (busy == 0) {
        busy = func_ov020_021db9b4();
    }
    if (busy == 0) {
        busy = func_ov020_022261f8();
    }

    data_ov020_0227f9cc.linkEnded = (busy == 0);
    if (busy != 0) {
        return 0;
    }
    if (func_ov020_021b8430() != 0) {
        return 1;
    }
    if (gOv020_PlayerTypes[turnPlayer] == 2) {
        func_ov020_02236454();
    } else {
        Ov020_RunTurnStep();
    }
    return 0;
}
